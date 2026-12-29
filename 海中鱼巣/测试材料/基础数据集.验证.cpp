#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>
#include "基础数据集.验证.h"
#include "../核心/新_基础数据集.服务.h"
#include "../核心/新_基础数据集.编码.h"
#include <algorithm>
#include <atomic>
#include <barrier>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <future>
#include <initializer_list>
#include <mutex>
#include <set>
#include <stdexcept>
#include <thread>

namespace DataL1 {
namespace {
using namespace 海中鱼巣;
using namespace 海中鱼巣::基础数据;
using 时钟 = std::chrono::steady_clock;
using 路径 = std::filesystem::path;
using 秒表 = std::chrono::nanoseconds;
using 码列 = std::vector<稳定码>;
constexpr std::uint64_t 兆 = 1ull << 20;
constexpr 库标识 库号{0x46,0x8d,0x9c,0x53,0x1b,0x38,0x43,0x5f,0x91,0xf6,0x18,0xb0,0x15,0x67,0xbb,0xfb};

void 断言(bool 通过, int 行) {
    if (!通过) throw std::runtime_error("DATA-L1 line " + std::to_string(行));
}
#define 核(...) 断言((__VA_ARGS__), __LINE__)
std::int64_t 当前() { return std::chrono::duration_cast<秒表>(时钟::now().time_since_epoch()).count(); }

路径 本轮() {
    wchar_t 标识[100]{};
    auto 长 = GetEnvironmentVariableW(L"HY_L1_RUN", 标识, 100);
    核(长 && 长 < 100 && std::wstring_view(标识).find_first_not_of(
        L"0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-_") == std::wstring_view::npos);
    路径 根 = LR"(D:\TEMP\海中鱼巣\DATA-L1-01)";
    根 /= 标识;
    for (auto 级 = 根; 级 != 级.root_path(); 级 = 级.parent_path()) {
        auto 状态 = GetFileAttributesW(级.c_str());
        核(状态 != INVALID_FILE_ATTRIBUTES && (状态 & FILE_ATTRIBUTE_DIRECTORY) && !(状态 & FILE_ATTRIBUTE_REPARSE_POINT));
    }
    return 根;
}
std::string 文件名(const 路径& 位置) {
    auto 文 = 位置.u8string();
    return {文.begin(), 文.end()};
}

// 在公开调用外记录。输出序列化在计时区间外，进程累计 I/O 不充当设备物理 I/O。
struct 实测 {
    路径 根 = 本轮();
    std::mutex 门;
    std::ofstream 样本, 证据;
    explicit 实测(const char* 名) {
        const auto 目录 = 根 / (std::string(名) + "-" + std::to_string(GetCurrentProcessId()));
        核(std::filesystem::create_directory(目录));
        for (auto* 出 : {&样本, &证据}) 出->exceptions(std::ios::badbit | std::ios::failbit);
        样本.open(目录 / "calls.csv");
        证据.open(目录 / "checks.txt");
        样本 << "tid,label,scale,items,due_ns,start_ns,end_ns,status,stage,hits,checked,pages,out_bytes\n";
        资源("begin");
    }
    void 资源(const char* 名) {
        PROCESS_MEMORY_COUNTERS_EX 用{};
        IO_COUNTERS 流{};
        核(GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&用), sizeof(用)) &&
            GetProcessIoCounters(GetCurrentProcess(), &流));
        证据 << 名 << " pid=" << GetCurrentProcessId() << " ns=" << 当前() << " peak_ws=" << 用.PeakWorkingSetSize
            << " private=" << 用.PrivateUsage << " read=" << 流.ReadTransferCount << " written=" << 流.WriteTransferCount
            << " faults=" << 用.PageFaultCount << std::endl;
        样本.flush();
    }
    template<class 调用> auto 量(const char* 名, std::uint64_t 档, std::uint64_t 数, 调用&& 做, std::int64_t 计划 = 0) {
        auto 起 = 当前();
        auto 回 = 做();
        auto 止 = 当前();
        std::uint64_t 命中数{}, 已查{}, 页数{}, 输出{};
        if constexpr (std::is_same_v<decltype(回), 读取结果>) {
            for (auto& 组 : 回.逐项) 命中数 += 组.size();
            if (回.批) { 已查 = 回.批->已查; 页数 = 回.批->页数; 输出 = 回.批->交付字节; }
        } else if constexpr (std::is_same_v<decltype(回), 发布结果>) 命中数 = 回.映射.size();
        else if constexpr (std::is_same_v<decltype(回), 核对结果>) {
            if (回.数量高字在前.size() == 1) 命中数 = 回.数量高字在前.front();
        }
        std::lock_guard 锁(门);
        样本 << GetCurrentThreadId() << ',' << 名 << ',' << 档 << ',' << 数 << ',' << 计划 << ',' << 起 << ','
             << 止 << ',' << static_cast<unsigned>(回.结果状态) << ',' << static_cast<unsigned>(回.失败阶段)
             << ',' << 命中数 << ',' << 已查 << ',' << 页数 << ',' << 输出 << '\n';
        return 回;
    }
    新_基础数据集 库;
    发布结果 写(变化组 组, const char* 名 = "publish", std::uint64_t 档 = 0, 结论 期望 = 结论::已发表) {
        const auto 数 = 组.项.size();
        发布请求 求{std::move(组)};
        auto 回 = 量(名, 档, 数, [&] { return 库.发布(求); });
        核(回.结果状态 == 期望);
        if (期望 == 结论::已发表) 核(回.映射.size() == 数 && 回.发表情况 == 确定性::已发表);
        else 核(回.发表情况 == 确定性::未发表);
        return 回;
    }
    读取结果 读(读取请求 求, const char* 名 = "read", std::uint64_t 档 = 0, 结论 期望 = 结论::完整已读) {
        auto 回 = 量(名, 档, 求.项.size(), [&] { return 库.读取(求); });
        核(回.结果状态 == 期望);
        if (期望 == 结论::完整已读) 核(回.逐项.size() == 求.项.size());
        return 回;
    }
    std::vector<命中> 查(读取项 项, const char* 名 = "range", std::uint64_t 档 = 0) {
        auto 回 = 读({{std::move(项)}}, 名, 档);
        return std::move(回.逐项.front());
    }
    记录 取(种类 类, const 稳定码& 码) {
        auto 列 = 查({按码项{类, 码}}, "point");
        核(列.size() == 1 && 列.front().编码 == 码 && 列.front().全项.has_value());
        return std::move(*列.front().全项);
    }
    void 判(核对请求 求, 结论 期望, std::uint64_t 数 = 0) {
        auto 回 = 量("check", 数, 1, [&] { return 库.核对(求); });
        核(回.结果状态 == 期望);
        if (期望 == 结论::已计数) 核(数 ? 回.数量高字在前 == std::vector<std::uint64_t>{数} : 回.数量高字在前.empty());
    }
    void 临时(std::uint64_t 页额 = 256 * 兆) {
        auto 答 = 量("memory", 页额, 1, [&] { return 库.打开({{}, 意图::独立临时, {}, 页额}); });
        核(答.结果状态 == 结论::已打开);
    }
    打开请求 持久(const char* 名, bool 新建, std::uint64_t 页额 = 256 * 兆, std::uint64_t 组额 = 4096) {
        打开请求 求{文件名(根 / 名), 新建 ? 意图::首建 : 意图::重开, 库号, 页额, 64 * 兆, 组额};
        auto 答 = 量(新建 ? "create" : "reopen", 页额, 1, [&] { return 库.打开(求); });
        核(答.结果状态 == 结论::已打开 && 答.原库 == 库号 && 答.已核收 != 新建);
        return 求;
    }
    void 核收() {
        核(量("accept", 0, 1, [&] { return 库.核收引导({库号, true}); }).结果状态 == 结论::已核收);
    }
    void 保存() {
        核(量("barrier", 0, 1, [&] { return 库.保存屏障({120000}); }).结果状态 == 结论::保存已确认);
    }
    void 检查() {
        核(量("checkpoint", 0, 1, [&] { return 库.形成检查点({}); }).结果状态 == 结论::检查点已生效);
    }
    void 关(bool 持久库 = false) {
        auto 答 = 量("close", 0, 1, [&] { return 库.关闭({}); });
        核(答.结果状态 == 结论::已关闭 && 答.收尾 == 确定性::已发表);
        if (持久库) 核(答.末次保存 == 保存结论::已确认 && 答.检查点核收 == 保存结论::已确认);
        资源("end");
    }
};
变化组 多点(std::size_t 数) {
    变化组 组;
    组.项.resize(数);
    return 组;
}
稳定码 码(const 发布结果& 回, std::size_t 序 = 0) { return 回.映射.at(序).编码; }
直接值 整(std::int64_t 值) { return 直接值{值}; }
读取项 直子(稳定码 起, std::int64_t 角色 = 1) { return {邻接项{起, 方向::出向, 边类::父子, 角色}}; }
读取项 字段(稳定码 点, 稳定码 键) { return {宿主字段项{点, 键}}; }
变化组 单项(变化项 项) { return {{std::move(项)}}; }
变化组 小组(const 稳定码& 键, const 稳定码& 目标) {
    本片位置 主{0};
    return {{{新节点{}}, {新字段{主, 键, 端点{目标}}}, {新字段{主, 键, 端点{目标}}},
             {新字段{主, 键, 整(-3)}}, {新字段{主, 键, 整(9)}}}};
}
void 逐码核(实测& 测, const 发布结果& 回) {
    for (auto& 项 : 回.映射) {
        核(项.后值.has_value());
        核(测.取(static_cast<种类>(项.后值->index()+1), 项.编码) == *项.后值);
    }
}
}

void Verification::Encoding() {
    实测 测("encoding");
    using 算 = 编码器;
    const auto 满 = UINT64_MAX;
    auto 进 = [](const 稳定码& 起, std::uint64_t 数) {
        auto 末 = 算::扩展界(起, 数);
        字节串 串;
        算::编码写出(串, 末);
        字节段 读(串);
        核(末 > 起 && 算::编码读入(读) == 末 && 读.empty());
        return 末;
    };
    auto 一 = 进({}, 1);
    核(进(进({}, UINT32_MAX), 1) == 进({}, 1ull << 32));
    核(进(进({}, INT64_MAX), 1) == 进({}, 1ull << 63));
    auto 双 = 进(进({}, 满), 1);
    核(算::全码比较(进(双, 1), 一) > 0);
    字节串 双满(17, 255);
    双满[0] = 2;
    字节段 输入(双满);
    auto 三 = 进(算::编码读入(输入), 1);
    字节串 出;
    算::编码写出(出, 三);
    字节串 预期(25);
    预期[0] = 3; 预期[8] = 1;
    核(输入.empty() && 出 == 预期 && 三 > 双);
    auto 拒绝 = [](字节串 文, 结论 应) {
        字节段 段(文);
        try { (void)算::编码读入(段); }
        catch (结论 错) { 核(错 == 应); return; }
        核(false);
    };
    拒绝({1}, 结论::材料不完整);
    拒绝({128, 0}, 结论::格式不支持);
    拒绝({1,0,0,0,0,0,0,0,0}, 结论::格式不支持);
    测.证据 << "pure values only: u32 sign u64 u128 carry, order, round-trip and rejection OK\n";
}

void Verification::Local() {
    实测 测("local");
    测.临时();
    auto 初 = 测.写(多点(5));
    auto 键 = 码(初), 他 = 码(初, 1), 父 = 码(初, 2), 二键 = 码(初, 3), 空 = 码(初, 4);
    auto 批 = 测.写(小组(键, 他), "1node4fields");
    逐码核(测, 批);
    auto 主 = 码(批);
    auto 范围 = 字段(主, 键);
    测.判({计数项{范围}}, 结论::已计数, 4);
    测.判({计数项{范围, true}}, 结论::已计数, 1);
    测.判({被引用项{空}}, 结论::核对不成立);
    测.判({被引用项{他}}, 结论::核对成立);
    测.判({相等项{范围, std::vector<字段内容>{他, 他, 整(-3), 整(9)}, 比较口径::内容}}, 结论::核对成立);
    测.判({相等项{范围, 码列{码(批,1),码(批,2),码(批,4),码(批,3)}}}, 结论::核对不成立);
    测.判({相等项{范围, std::vector<字段内容>{稳定码{}}, 比较口径::内容}}, 结论::空编码);
    核(测.查({目标引用项{他, 键}}).size() == 2 && 测.查({目标引用项{他}}).size() == 2);
    核(测.查({闭包项{键}}).size() == 4 && 测.查({闭包项{主}}).size() == 4);
    测.读({{{按码项{种类::节点, 码(批, 1)}}}}, "wrong_kind", 0, 结论::对象类别不符);
    auto 边 = 测.写({{{新节点{父, 1}}, {新边{本片位置{0}, 主, 边类::父子, 2}},
        {新边{主, 他, 边类::兄弟, 3}}, {新字段{主, 二键, 整(INT64_MAX)}},
        {新字段{空, 二键, 整(INT64_MIN)}}, {新字段{他, 键, 直接值{std::string("9")}}},
        {新字段{他, 他, 直接值{std::string("tag")}}}}});
    auto 子 = 码(边);
    auto 联 = 测.查({固定投影项{{父,空},{父,空},边类::父子,1,二键}});
    核(联.size() == 5 && std::count_if(联.begin(), 联.end(), [](const auto& x){return x.依据 == 来源::投影;}) == 1);
    核(测.查({邻接项{子, 方向::入向, 边类::父子}}).at(0).编码 == 边.映射[0].父边);
    核(测.查({邻接项{他, 方向::入向, 边类::兄弟, 3, 主}}).size() == 1);
    核(测.查({自键项{直接值{std::string("tag")}}}).at(0).对应节点 == 他);
    核(测.查({逆查项{二键, 整数区间{INT64_MIN, INT64_MAX, true, false}}}).size() == 1);
    核(测.查({逆查项{二键, 整数区间{INT64_MIN, INT64_MAX, false, false}}}).empty());
    读取项 联查{逆查项{键, 字段内容{整(9)}}, {{二键, 字段内容{整(INT64_MAX)}}}, {键}};
    auto 实 = 测.查(联查);
    核(实.size() == 1 && 实[0].附带.size() == 4 && 实[0].条件项.size() == 1);
    auto 前 = 测.取(种类::字段, 码(批, 3));
    auto 同 = 单项({改字段{码(批,3), 整(-3)}});
    测.写(同, "same", 0, 结论::零变化);
    auto 新 = 测.写({{{改字段{码(批,3), 整(4)},true,true},{改边{码(边,2),{他,主,边类::兄弟,3}}}}, {前}});
    核(新.映射[0].前值 == 前 && 新.映射[0].后值 == 测.取(种类::字段, 码(批,3)));
    同.前提.push_back(前);
    测.写(同, "changed", 0, 结论::必要前提变化);
    核(测.查({邻接项{他,方向::入向,边类::兄弟}}).empty());
    核(测.查({邻接项{他,方向::出向,边类::兄弟}}).at(0).编码 == 码(边,2));
    测.写({{{改字段{码(批,1), 整(4)}}, {删除项{{种类::节点, 他}}}}}, "atomic_reject",0,结论::仍被引用);
    核(测.取(种类::字段, 码(批,1)) == *批.映射[1].后值);
    测.写(单项({改字段{码(批,1), 整(4)}}));
    核(测.查({目标引用项{他}}).size() == 1);
    auto 互 = 测.写({{{新节点{}},{新节点{}},
        {新字段{本片位置{0},键,端点{本片位置{1}}}}, {新字段{本片位置{1},键,端点{本片位置{0}}}}}});
    逐码核(测, 互);
    变化组 删;
    for (std::size_t i=0;i<4;++i) 删.项.push_back({删除项{{i<2 ? 种类::节点 : 种类::字段,码(互,i)}}});
    测.写(std::move(删));
    测.读({{{按码项{种类::节点,码(互)}}}}, "gone",0,结论::对象未找到);
    auto 片 = 测.量("seal",0,1,[&]{return 测.库.封存({多点(1)});});
    核(片.已封 && 片.结果状态 == 结论::已封存);
    auto 另 = 测.库.封存({多点(1)});
    核(另.已封.has_value());
    auto 发片 = [&](const 片段& 乙){return 测.量("sealed_publish",0,2,[&]{
        return 测.库.发布({std::vector<片段>{*片.已封,乙}});});};
    核(发片(*片.已封).结果状态 == 结论::重复或基数冲突);
    auto 联发 = 发片(*另.已封);
    核(联发.结果状态 == 结论::已发表 && 联发.映射.size() == 2 && 码(联发) != 码(联发,1));
    逐码核(测, 联发);
    auto 非法 = 多点(1);
    非法.前提.push_back(集合要求{直子({}),std::vector<std::uint64_t>{},true});
    核(测.库.封存({非法}).结果状态 == 结论::空编码);
    auto 字 = 测.写(单项({新字段{子,键,直接值{std::string(40000,'x')}}}));
    逐码核(测, 字);
    auto 限 = 直子(父);
    限.同宿主 = {{键, 字段内容{直接值{std::string(40000,'x')}}},{二键, 字段内容{整(5)}}};
    窗口 界{5,1000,16*兆,10,48};
    for (unsigned i=0;i<2;++i) {
        auto 无 = 测.读({{限}, 界}, "filtered",i,结论::批已到末端);
        核(无.批 && 无.批->已查 == 1 && 无.批->已交 == 0 && 无.批->到末端 && 无.批->末键);
        std::reverse(限.同宿主.begin(), 限.同宿主.end());
    }
    限.同宿主.pop_back();
    测.读({{限},界},"too_large",0,结论::资源失败);
    界.检查页 = 0;
    测.读({{限},界},"zero_budget",0,结论::入口非法);
    测.证据 << "5 record identities; host/key/reverse/reference projections; typed equality; swap; no partial write; sealed fragments; bounded zero hits OK\n";
    测.关();
}

void Verification::Limits() {
    // 两个临时实例分别由正式入口发号，在完全相同的建库顺序下比较后继。
    auto 试 = [](bool 加核对) {
        实测 测(加核对 ? "limits" : "limitsbase");
        测.临时(兆);
        auto 点 = 测.写(多点(3));
        auto 主 = 码(点), 键 = 码(点,1), 余 = 码(点,2);
        auto 初 = 测.写({{{新字段{主,键,整(1)}},{新边{主,余,边类::父子,2}}}});
        if (加核对) {
            测.写(单项({改字段{码(初),整(1)}}),"noop",0,结论::零变化);
            auto 限 = 测.写({{{删除项{{种类::边,码(初,1)}}},
                {新字段{主,键,直接值{std::string(2*兆,'d')}}}}},"over_limit",0,结论::资源失败);
            核(限.映射.empty() && 测.取(种类::边,码(初,1)) == *初.映射[1].后值);
            测.判({计数项{字段(主,键)}},结论::已计数,1);
            测.判({被引用项{余}},结论::核对成立);
        }
        auto 继 = 码(测.写(多点(1)));
        测.写({{{删除项{{种类::边,码(初,1)}}},{删除项{{种类::节点,余}}}}});
        测.判({被引用项{余}},结论::对象未找到);
        核(测.查(直子(主)).empty());
        测.关();
        return 继;
    };
    auto 基准 = 试(false);
    核(试(true) == 基准);
}

void Verification::Concurrent() {
    实测 测("concurrent");
    测.临时();
    auto 初 = 测.写(多点(6));
    auto 甲 = 码(初), 乙 = 码(初,1), 子 = 码(初,2), 键 = 码(初,3), 目 = 码(初,4), 独 = 码(初,5);
    auto 双写 = [&](变化组 一, 变化组 二) {
        std::barrier 起(2);
        auto 办 = [&](变化组 组) {
            发布请求 求{std::move(组)};
            起.arrive_and_wait();
            return 测.量("race",0,1,[&]{ return 测.库.发布(求); });
        };
        auto 线程 = std::async(std::launch::async, 办, std::move(一));
        auto 后 = 办(std::move(二));
        return std::pair{线程.get(),std::move(后)};
    };
    auto 唯一 = 单项({新字段{独,键,整(2)}});
    唯一.前提.push_back(集合要求{字段(独,键),std::vector<std::uint64_t>{},true});
    auto 重复 = 唯一;
    重复.项.push_back(唯一.项.front());
    测.写(重复, "duplicate",0,结论::重复或基数冲突);
    auto [先, 后] = 双写(唯一, 唯一);
    if (先.结果状态 != 结论::已发表) std::swap(先, 后);
    核(先.结果状态 == 结论::已发表 && 后.结果状态 == 结论::必要前提变化);
    核(测.查(字段(独,键)).at(0).编码 == 码(先));
    for (unsigned i=0;i<32;++i) {
        auto 点 = 码(测.写(多点(1)));
        auto [删, 引] = 双写(单项({删除项{{种类::节点,点}}}), 单项({新字段{独,键,端点{点}}}));
        if (删.结果状态 == 结论::已发表) {
            核(引.结果状态 == 结论::引用目标未找到);
            测.读({{{按码项{种类::节点,点}}}},"deleted",0,结论::对象未找到);
        } else {
            核(删.结果状态 == 结论::仍被引用 && 引.结果状态 == 结论::已发表);
            核(测.查({目标引用项{点}}).at(0).编码 == 码(引));
        }
    }
    auto 初始 = 测.写({{{新边{甲,子,边类::父子,1}},{新字段{子,键,端点{目}}}}});
    auto 边 = 码(初始), 字 = 码(初始,1);
    std::barrier 起(3);
    auto 写者 = [&](unsigned 号) {
        起.arrive_and_wait();
        for (unsigned i=0;i<256;++i) {
            bool 换 = (i % 2) == 号;
            const auto& 新父 = 换 ? 乙 : 甲;
            变化组 组{{{改边{边,{新父,子,边类::父子,1}}},
                {改字段{字,换 ? 写入内容{整(19)} : 写入内容{端点{目}}}}}};
            if (号) std::reverse(组.项.begin(), 组.项.end());
            auto 回 = 测.量("opposite_write",号,2,[&]{return 测.库.发布({std::move(组)});});
            核(回.结果状态 == 结论::已发表 || 回.结果状态 == 结论::零变化);
        }
    };
    auto 一 = std::async(std::launch::async, 写者,0u);
    auto 二 = std::async(std::launch::async, 写者,1u);
    起.arrive_and_wait();
    for (unsigned i=0;i<1024;++i) {
        auto 读 = 测.读({{直子(甲),直子(乙),字段(子,键),{目标引用项{目}}}},"atomic_read");
        const auto& 列 = 读.逐项;
        核(列[0].size()+列[1].size() == 1 && 列[2].size() == 1);
        auto 原 = !列[0].empty();
        核(列[原 ? 0 : 1][0].编码 == 边 && 列[2][0].编码 == 字);
        核(std::get<字段关系>(*列[2][0].全项).内容 == (原 ? 字段内容{目} : 字段内容{整(19)}));
        核(列[3].size() == (原 ? 1 : 0));
    }
    一.get(); 二.get();
    测.证据 << "unique insertion, delete vs ref x32, opposite updates x512, joint reads x1024 OK\n";
    测.关();
}

namespace {
void 存回执(const 路径& 文件, const 码列& 码表) {
    核(!std::filesystem::exists(文件));
    std::ofstream 出(文件,std::ios::binary);
    出.exceptions(std::ios::badbit | std::ios::failbit);
    字节串 文;
    for (auto& 号 : 码表) 编码器::编码写出(文,号);
    出.write(reinterpret_cast<const char*>(文.data()),文.size());
    出.close();
}
码列 读回执(const 路径& 文件, std::size_t 数) {
    auto 长 = std::filesystem::file_size(文件);
    核(长 && 长 <= 兆 && !(GetFileAttributesW(文件.c_str()) & FILE_ATTRIBUTE_REPARSE_POINT));
    std::ifstream 入(文件,std::ios::binary);
    字节串 文(长);
    核(入.read(reinterpret_cast<char*>(文.data()),长).good());
    字节段 读(文);
    码列 表;
    while (!读.empty()) 表.push_back(编码器::编码读入(读));
    核(表.size() == 数 && std::is_sorted(表.begin(),表.end()) && std::adjacent_find(表.begin(),表.end()) == 表.end());
    return 表;
}
std::string 长值(std::size_t 长) { return std::string(长,'p') + std::string("\0tail",5); }
void 核原码(实测& 测, const 码列& 号, std::int64_t 现值) {
    核(测.取(种类::节点,号[0]) == 记录{节点{号[0]}});
    核(测.取(种类::边,号[2]) == 记录{外部关系{号[2],号[0],号[1],边类::父子,7}});
    核(测.取(种类::字段,号[3]) == 记录{字段关系{号[3],号[1],号[0],号[0]}});
    核(测.取(种类::字段,号[4]) == 记录{字段关系{号[4],号[1],号[0],直接值{长值(70000)}}});
    核(测.取(种类::字段,号[5]) == 记录{字段关系{号[5],号[0],号[0],整(现值)}});
    核(测.查({自键项{整(现值)}}).at(0).编码 == 号[5]);
    核(测.查({目标引用项{号[0],号[0]}}).at(0).编码 == 号[3]);
    测.读({{{按码项{种类::节点,号[6]}}}},"gone",0,结论::对象未找到);
    核(测.取(种类::节点,号[7]) == 记录{节点{号[7]}});
}
}
void Verification::Create() {
    实测 测("create");
    auto 开 = 测.持久("restart",true);
    开.用途 = 意图::重开;
    新_基础数据集 重;
    核(测.量("occupied",0,1,[&]{return 重.打开(开);}).结果状态 == 结论::已占用);
    auto 初 = 测.写({{{新节点{}},{新节点{本片位置{0},7}},
        {新字段{本片位置{1},本片位置{0},端点{本片位置{0}}}},
        {新字段{本片位置{1},本片位置{0},直接值{长值(70000)}}},
        {新字段{本片位置{0},本片位置{0},整(100)}}}},"bootstrap");
    核(初.保存情况 == 保存结论::已确认 && 初.映射[1].父边.has_value());
    逐码核(测, 初);
    测.核收();
    auto 跨 = 测.写(多点(4097),"reserve");
    核(跨.保存情况 == 保存结论::尚未确认);
    auto 零 = 测.量("request",0,1,[&]{return 测.库.保存屏障({0});});
    核(零.结果状态 == 结论::屏障超时未确认 || 零.结果状态 == 结论::保存已确认);
    测.保存();
    测.检查();
    测.写(单项({删除项{{种类::节点,码(跨)}}}));
    auto 尾 = 码(测.写(多点(1)));
    码列 号{码(初),码(初,1),*初.映射[1].父边,码(初,2),码(初,3),码(初,4),码(跨),尾};
    核原码(测,号,100);
    测.关(true);
    存回执(测.根/"first.ids",号);
}
void Verification::Reopen() {
    实测 测("reopen");
    auto 号 = 读回执(测.根/"first.ids",8);
    {
        新_基础数据集 错;
        打开请求 求{文件名(测.根/"restart"),意图::重开,库号};
        求.预期库[0] ^= 1;
        核(测.量("wrong_id",0,1,[&]{return 错.打开(求);}).结果状态 == 结论::库身份不符);
    }
    测.持久("restart",false);
    核原码(测,号,100);
    测.写(多点(1),"before_accept",0,结论::未开放或已停门);
    测.核收();
    auto 原 = 测.取(种类::字段,号[5]);
    auto 答 = 测.写({{{改字段{号[5],整(101)},true,true},{新节点{}}},{原}},"continue");
    核(码(答) == 号[5] && 码(答,1) > 号.back());
    号.push_back(码(答,1));
    测.保存();
    核原码(测,号,101);
    测.关(true);
    存回执(测.根/"second.ids",号);
}
void Verification::Verify() {
    实测 测("verify");
    auto 号 = 读回执(测.根/"second.ids",9);
    测.持久("restart",false);
    核原码(测,号,101);
    核(测.取(种类::节点,号.back()) == 记录{节点{号.back()}});
    测.核收();
    测.关(true);
}

namespace {
constexpr std::size_t 宽 = 4096;
constexpr std::array<std::pair<std::size_t,std::size_t>,3> 位置{{{0,宽-1},{1,2},{宽/2,宽/2+1}}};
void 核同组(实测& 测, const 码列& 号, bool 末次) {
    auto 列 = 测.查(字段(号[0],号[1]),末次 ? "settled" : "long_read",宽);
    核(列.size() == 宽);
    for (std::size_t i=0;i<宽;++i) 核(列[i].编码 == 号[i+2] && 列[i].全项.has_value());
    for (auto [甲,乙] : 位置) {
        const auto& 左 = std::get<字段关系>(*列[甲].全项);
        const auto& 右 = std::get<字段关系>(*列[乙].全项);
        核(左.内容 == 右.内容);
        if (末次) 核(左.内容 == 字段内容{整(128)});
    }
}
}

void Verification::Interleave() {
    实测 测("interleave");
    测.持久("mixed",true);
    auto 基 = 测.写(多点(2));
    逐码核(测,基);
    测.核收();
    码列 号{码(基),码(基,1)};
    变化组 组;
    组.项.assign(宽,变化项{新字段{号[0],号[1],整(0)}});
    auto 回 = 测.写(std::move(组),"wide_birth",宽);
    for (auto& 项 : 回.映射) 号.push_back(项.编码);
    测.保存();
    std::barrier 起(5);
    auto 改 = [&](unsigned 路) {
        const auto [甲,乙] = 位置[路];
        起.arrive_and_wait();
        for (int i=1;i<=128;++i) {
            变化组 变{{{改字段{号[甲+2],整(i)}},{改字段{号[乙+2],整(i)}}}};
            if (i%2) std::reverse(变.项.begin(),变.项.end());
            测.写(std::move(变),"pair_write",路);
        }
    };
    auto 一 = std::async(std::launch::async,改,0u);
    auto 二 = std::async(std::launch::async,改,1u);
    auto 三 = std::async(std::launch::async,改,2u);
    auto 读 = std::async(std::launch::async,[&] {
        起.arrive_and_wait();
        for (int i=0;i<128;++i) 核同组(测,号,false);
    });
    起.arrive_and_wait();
    测.检查();
    测.保存();
    一.get(); 二.get(); 三.get(); 读.get();
    核同组(测,号,true);
    // 正常关闭与最后一个新建请求竞争，以实际回执决定重开时应有的成员。
    std::barrier 闸(2);
    auto 写 = std::async(std::launch::async,[&]{
        发布请求 末{单项({新节点{号[0],1}})};
        闸.arrive_and_wait();
        return 测.量("at_close",0,1,[&]{return 测.库.发布(末);});
    });
    闸.arrive_and_wait();
    auto 关 = 测.量("close",0,1,[&]{return 测.库.关闭({});});
    auto 尾 = 写.get();
    核(关.结果状态 == 结论::已关闭 && 关.收尾 == 确定性::已发表 &&
        关.末次保存 == 保存结论::已确认 && 关.检查点核收 == 保存结论::已确认);
    if (尾.结果状态 == 结论::已发表) {
        核(尾.发表情况 == 确定性::已发表);
        号.push_back(码(尾));
    } else 核(尾.结果状态 == 结论::未开放或已停门 && 尾.发表情况 == 确定性::未发表);
    测.资源("end");
    存回执(测.根/(号.size()==宽+2 ? "closed.ids" : "accepted.ids"),号);
}
void Verification::AfterClose() {
    实测 测("afterclose");
    const bool 接受 = std::filesystem::exists(测.根/"accepted.ids");
    核(接受 != std::filesystem::exists(测.根/"closed.ids"));
    auto 号 = 读回执(测.根/(接受 ? "accepted.ids" : "closed.ids"),宽+2+接受);
    测.持久("mixed",false);
    核同组(测,号,true);
    auto 子 = 测.查(直子(号[0]));
    核(子.size() == (接受 ? 1u : 0u));
    if (接受) 核(子[0].对应节点 == 号.back());
    测.核收();
    测.关(true);
}

namespace {
void 固定范围对照(const char* 名, std::initializer_list<int> 档位, bool 观测窗口) {
    实测 测(名);
    测.临时(1024*兆);
    auto 基 = 测.写(多点(4));
    auto 父 = 码(基), 外 = 码(基,1), 键 = 码(基,2), 目标 = 码(基,3);
    auto 子表 = 测.写({{{新节点{父,1}},{新字段{本片位置{0},键,整(42)}}}});
    auto 子 = 码(子表);
    auto 筛 = 直子(父);
    筛.同宿主.push_back({键,字段内容{整(42)}});
    读取项 反{逆查项{键,字段内容{整(42)}}};
    auto 只码 = 筛; 只码.只取身份 = true;
    auto 变 = 码(测.写(单项({新字段{外,键,整(-1)}})));
    std::size_t 已有{};
    for (auto 档 : 档位) {
        while (已有 < 1000ull * 档) {
            变化组 组;
            for (unsigned i=0;i<500;++i) {
                组.项.push_back({新节点{外,1}});
                组.项.push_back({新字段{本片位置{2ull*i},键,整(42)}});
            }
            测.写(std::move(组),"grow",档);
            已有 += 500;
        }
        测.资源("scale_ready");
        auto 起 = 当前();
        for (unsigned i=0;i<1000;++i) {
            auto 时 = 起 + 500000ll*i;
            std::this_thread::sleep_until(时钟::time_point(std::chrono::duration_cast<时钟::duration>(秒表(时))));
            读取请求 求{{{按码项{种类::节点,子}}}};
            auto 点 = 测.量("fixed_point",档,1,[&]{return 测.库.读取(求);},时);
            核(点.结果状态 == 结论::完整已读 && 点.逐项[0][0].编码 == 子);
            auto 命 = 测.查(筛,"fixed_range",档);
            核(命.size() == 1 && 命[0].对应节点 == 子 && 命[0].条件项.size() == 1);
            auto 号 = 测.查(只码,"fixed_ids",档);
            核(号.size() == 1 && !号[0].全项 && 号[0].编码 == 命[0].编码);
            auto 写 = 单项({改字段{变,整(-2-(i%2==0 ? 1 : 0))},true,true});
            auto 记录值 = 测.写(写,"fixed_replace",档);
            核(测.取(种类::字段,变) == 记录值.映射[0].后值);
            测.写(写,"fixed_same",档,结论::零变化);
        }
        if (观测窗口) {
            // 逐笔见证驱动范围的候选数量、续键、交付量和实际访问页数。
            // 诊断另取窗口回执，不把这条有界路径的成本混入原无界请求。
            for (unsigned i=0;i<64;++i) for (bool 身份 : {false,true}) {
                读取请求 批{{身份 ? 只码 : 筛},窗口{8,256,16*兆,8,兆}};
                auto 回=测.读(std::move(批),身份 ? "window_ids" : "window_range",档,结论::批已到末端);
                核(回.批 && 回.批->已查==1 && 回.批->已交==1 && 回.批->到末端 && 回.批->末键);
                核(回.逐项[0].size()==1 && 回.批->交付字节 && 回.批->页数);
                const auto& 项=回.逐项[0][0];
                核(项.对应节点==子 && 项.编码==子表.映射[0].父边 && 项.全项.has_value()!=身份);
                核(项.条件项.size()==1 && 项.条件项[0].编码==码(子表,1) && 项.条件项[0].内容==字段内容{整(42)});
            }
        } else for (unsigned i=0;i<5;i++) {
            auto 候 = 测.查(反,"explicit_reverse",档);
            核(候.size() == 已有 + 1);
        }
        for (unsigned i=0;i<256;i++) {
            auto 小 = 测.写(小组(键,目标),"fixed_create",档);
            逐码核(测,小);
            变化组 删;
            for (std::size_t n=0;n<5;++n) 删.项.push_back({删除项{{n ? 种类::字段 : 种类::节点,码(小,n)}}});
            测.写(std::move(删),"fixed_detach",档);
        }
        测.证据 << "remote_hosts=" << 已有 << " remote_edges=" << 已有 << " local_hits=1\n";
        测.资源("scale_end");
    }
    测.关();
}
}

void Verification::Scaling() { 固定范围对照("scaling",{1,10,100},false); }

void Verification::Locality() {
    // 每档从独立的相同初态开始，正式各次调用仍按原有频次和投递间隔记录。
    固定范围对照("locality1",{1},true);
    固定范围对照("locality10",{10},true);
    固定范围对照("locality100",{100},true);
}

void Verification::Million() {
    实测 测("million");
    测.临时(2048*兆);
    auto 基 = 测.写(多点(3));
    auto 父 = 码(基), 子 = 码(基,1), 另 = 码(基,2);
    constexpr std::size_t 总 = 1000000;
    码列 全部;
    全部.reserve(总);
    while (全部.size() < 总) {
        变化组 增;
        增.项.assign(2000,变化项{新边{父,子,边类::父子,1}});
        auto 回 = 测.写(std::move(增),"edge_append",全部.size());
        for (const auto& 项 : 回.映射) {
            核(全部.empty() || 全部.back() < 项.编码);
            全部.push_back(项.编码);
        }
        if (全部.size()%100000 == 0) 测.资源("edge_growth");
    }
    auto 范 = 直子(父); 范.只取身份 = true;
    测.判({计数项{范}},结论::已计数,总);
    测.判({相等项{范,全部}},结论::核对成立);
    for (auto 位 : {std::size_t{0},总-1}) {
        auto 原 = 全部[位];
        全部[位] = 码(基);
        测.判({相等项{范,全部}},结论::核对不成立);
        全部[位] = 原;
    }
    窗口 批{4096,100000,2048*兆,4096,4*兆};
    std::size_t 处{};
    for (;;) {
        auto 段 = 测.量("batch",总,4096,[&]{return 测.库.读取({{范},批});});
        核(段.批 && (段.结果状态 == 结论::批已推进 || 段.结果状态 == 结论::批已到末端));
        for (auto& 项 : 段.逐项[0]) 核(项.编码 == 全部.at(处++));
        if (段.批->到末端) break;
        核(段.批->末键 && 段.批->已查 > 0);
        批.上次 = std::move(段.批->末键);
    }
    核(处 == 总);
    批.上次.reset();
    批.下界 = 全部[40]; 批.上界 = 全部[100];
    auto 零 = 测.读({{直子(父,2)},批},"zero_hits",总,结论::批已到末端);
    核(零.逐项[0].empty() && 零.批->已查 == 60);
    批.返回项 = 15;
    auto 首 = 测.读({{范},批},"head",总,结论::批已推进);
    核(首.逐项[0].size() == 15 && 首.逐项[0].back().编码 == 全部[54]);
    批.上次 = 首.批->末键;
    测.写(单项({改边{全部[55],{另,子,边类::父子,1}}}),"move");
    auto 续 = 测.读({{范},批},"after_move",总,结论::批已推进);
    核(续.逐项[0][0].编码 == 全部[56] && 测.查(直子(另))[0].编码 == 全部[55]);
    测.判({计数项{范}},结论::已计数,总-1);
    测.证据 << "ordered_batch_ids=" << 处 << " post_migration=" << 总-1 << std::endl;
    测.关();
}

void Verification::Capacity() {
    实测 测("capacity");
    测.持久("bulk",true);
    auto 对 = 测.写(多点(2));
    auto 宿主 = 码(对), 键 = 码(对,1);
    逐码核(测,对);
    测.核收();
    constexpr std::size_t 长 = 65536;
    码列 表;
    auto 文 = [](std::size_t 位) {
        auto 头 = std::to_string(位);
        头.resize(长,static_cast<char>('A'+位%26));
        return 头;
    };
    for (std::size_t 大小 : {128,512,2048}) {
        while (表.size()*长 < 大小*兆) {
            变化组 组;
            for (unsigned i=0;i<64;++i) 组.项.push_back({新字段{宿主,键,直接值{文(表.size()+i)}}});
            auto 回 = 测.写(std::move(组),"bulk_append",大小);
            for (auto& 项 : 回.映射) 表.push_back(项.编码);
            if (表.size() % 1024 == 0) {
                测.保存();
                测.检查();
                测.证据 << "payload_MiB=" << 表.size()/16 << std::endl;
                测.资源("bulk");
            }
        }
        auto 取 = [&](std::size_t 位,const char* 名) {
            auto 列 = 测.查({按码项{种类::字段,表.at(位)}},名,大小);
            核(列.size() == 1 && 列[0].全项 == 记录{字段关系{表[位],宿主,键,直接值{文(位)}}});
        };
        for (unsigned i=0;i<256;++i) {
            取((997ull*i)%表.size(),"spread");
            取(1,"hot");
        }
        取(表.size()-1,"last");
        取(表.size()/2,"middle");
        std::barrier 同起(4);
        auto 任务 = [&]{ 同起.arrive_and_wait(); 取(表.size()/4,"shared_read"); };
        auto 一 = std::async(std::launch::async,任务);
        auto 二 = std::async(std::launch::async,任务);
        auto 三 = std::async(std::launch::async,任务);
        任务(); 一.get(); 二.get(); 三.get();
        测.资源("sampled");
    }
    测.关(true);
    码列 实取{宿主,键};
    实取.insert(实取.end(),表.begin(),表.end());
    存回执(测.根/"bulk.ids",实取);
}

void Verification::ColdRead() {
    实测 测("cold");
    auto 号 = 读回执(测.根/"bulk.ids",32770);
    测.持久("bulk",false);
    auto 范 = 字段(号[0],号[1]);
    范.只取身份 = true;
    码列 全部(号.begin()+2,号.end());
    测.判({相等项{范,全部}},结论::核对成立);
    for (std::size_t i=0;i<1024;++i) {
        const auto 位 = (i*997) % 全部.size();
        auto 头 = std::to_string(位);
        头.resize(65536,static_cast<char>('A'+位%26));
        核(测.取(种类::字段,全部[位]) == 记录{字段关系{全部[位],号[0],号[1],直接值{头}}});
    }
    测.核收();
    测.证据 << "restored_ids=" << 全部.size() << " checked_values=1024" << std::endl;
    测.关(true);
}

namespace {
void 投递对照(const char* 名, const char* 路, std::uint64_t 槽数) {
    实测 测(名);
    测.持久(路,true,256*兆,槽数);
    auto 基 = 测.写(多点(2));
    逐码核(测,基); 测.核收();
    auto 宿 = 码(基), 键 = 码(基,1);
    std::atomic_uint64_t 接收{}, 拒收{};
    码列 返回码(1720);
    int 基位{};
    for (int 速率 : {100,2000,12000,200,20}) {
        const int 次数 = 速率 == 20 ? 120 : 400;
        std::barrier 起(5);
        const auto 始 = 当前() + 20000000;
        auto 办 = [&](int 号) {
            起.arrive_and_wait();
            for (int i=号;i<次数;i+=4) {
                auto 时 = 始 + 1000000000ll*i/速率;
                std::this_thread::sleep_until(时钟::time_point(std::chrono::duration_cast<时钟::duration>(秒表(时))));
                发布请求 求{单项({新字段{宿,键,整(基位+i)}})};
                auto 答 = 测.量("pressure",速率,1,[&]{return 测.库.发布(求);},时);
                if (答.结果状态 == 结论::已发表) {
                    核(答.发表情况 == 确定性::已发表 && 答.映射.size() == 1 && 码(答) != 稳定码{});
                    返回码[基位+i] = 码(答);
                    ++接收;
                } else {
                    核(答.结果状态 == 结论::资源失败 && 答.失败阶段 == 阶段::预留 &&
                        答.发表情况 == 确定性::未发表 && 答.映射.empty());
                    ++拒收;
                }
            }
        };
        std::vector<std::future<void>> 写者;
        for (int i=0;i<4;++i) 写者.push_back(std::async(std::launch::async,办,i));
        起.arrive_and_wait();
        std::this_thread::sleep_for(std::chrono::milliseconds(25));
        测.保存();
        测.检查();
        for (auto& 线 : 写者) 线.get();
        测.保存();
        测.判({计数项{字段(宿,键)}},结论::已计数,接收.load());
        测.证据 << "rate=" << 速率 << " accepted=" << 接收 << " refused=" << 拒收 << std::endl;
        测.资源("drained");
        基位 += 次数;
    }
    核(接收 > 0 && 接收 + 拒收 == 返回码.size());
    auto 核账 = 测.查(字段(宿,键),"receipts");
    核(核账.size() == 接收);
    std::set<std::int64_t> 见;
    码列 号{宿,键};
    std::ofstream 账(测.根/(std::string(路)+".tokens"));
    账.exceptions(std::ios::badbit | std::ios::failbit);
    for (auto& 行 : 核账) {
        const auto& 项 = std::get<字段关系>(行.全项.value());
        auto 标 = std::get<std::int64_t>(std::get<直接值>(项.内容));
        核(标 >= 0 && 返回码.at(标) == 项.编码 && 项.宿主 == 宿 && 项.键 == 键 && 见.insert(标).second);
        号.push_back(项.编码);
        账 << 标 << '\n';
    }
    账.close();
    存回执(测.根/(std::string(路)+".ids"),号);
    测.关(true);
}
}
void Verification::Pressure() { 投递对照("pressure","backlog",2); }
void Verification::GroupWrite() { 投递对照("group","default",4096); }

void Verification::Ledger() {
    for (auto 路 : {"backlog","default"}) {
        实测 测(路 == std::string_view("backlog") ? "smallbook" : "normalbook");
        std::ifstream 账(测.根/(std::string(路)+".tokens"));
        std::int64_t 标{};
        std::vector<std::int64_t> 实;
        while (账 >> 标) 实.push_back(标);
        核(账.eof() && !实.empty() && 实.size() <= 1720);
        auto 号 = 读回执(测.根/(std::string(路)+".ids"),实.size()+2);
        测.持久(路,false);
        auto 列 = 测.查(字段(号[0],号[1]),"all_tokens");
        核(列.size() == 实.size());
        for (std::size_t i=0;i<实.size();++i)
            核(列[i].全项 == 记录{字段关系{号[i+2],号[0],号[1],整(实[i])}});
        测.证据 << "identical=" << 实.size() << " excluded=" << 1720-实.size() << std::endl;
        测.核收();
        测.关(true);
    }
}

namespace {
// 连续采用原常规档。到达时点不由前一笔、检查点或保存屏障的完成时点决定。
constexpr int 每秒 = 200, 秒数 = 24, 总笔数 = 每秒 * 秒数;
void 核持续(实测& 测, const 码列& 号, const std::vector<int>& 标) {
    核(号.size() == 总笔数 + 2 && 标.size() == 总笔数);
    for (int i = 0; i < 2; ++i)
        核(测.取(种类::节点,号[i]) == 记录{节点{号[i]}});
    auto 列 = 测.查(字段(号[0],号[1]),"steady_range");
    核(列.size() == 总笔数);
    std::vector<bool> 已见(总笔数);
    for (int i = 0; i < 总笔数; ++i) {
        核(标[i] >= 0 && 标[i] < 总笔数 && !已见[标[i]]);
        已见[标[i]] = true;
        核(列[i].全项 == 记录{字段关系{号[i+2],号[0],号[1],整(标[i])}});
    }
    测.证据 << "exact=" << 列.size() << std::endl;
}
}

void Verification::SteadyInput() {
    实测 测("steady");
    测.持久("continuous",true);
    auto 基 = 测.写(多点(2));
    逐码核(测,基);
    测.核收();
    码列 号{码(基),码(基,1)};
    std::vector<std::pair<稳定码,int>> 返回(总笔数);
    std::vector<std::int64_t> 取材时(总笔数);
    const auto 始 = 当前() + 100000000LL;
    const auto 截止 = 始 + 45000000000LL;
    auto 到时 = [&](std::int64_t 时) {
        std::this_thread::sleep_until(时钟::time_point(std::chrono::duration_cast<时钟::duration>(秒表(时))));
        核(当前() < 截止);
    };
    auto 写 = [&](int 路) {
        for (int i = 路; i < 总笔数; i += 4) {
            const auto 计划 = 始 + i * 1000000000LL / 每秒;
            到时(计划);
            取材时[i] = 当前();
            发布请求 求{单项({新字段{号[0],号[1],整(i)}})};
            auto 答 = 测.量("steady_write",i,1,[&]{ return 测.库.发布(求); },计划);
            核(答.结果状态 == 结论::已发表 && 答.发表情况 == 确定性::已发表 &&
                答.映射.size() == 1 && 码(答) != 稳定码{});
            返回[i] = {码(答),i};
        }
    };
    auto 最终保存 = [&] {
        constexpr int 秒 = 秒数;
        const auto 计划 = 始 + 秒 * 1000000000LL;
        到时(计划);
        auto 答 = 测.量("steady_barrier",秒,1,[&]{ return 测.库.保存屏障({3000}); },计划);
        核(答.结果状态 == 结论::保存已确认);
        std::lock_guard 锁(测.门);
        测.资源("saved");
    };
    测.证据 << "rate=" << 每秒 << " writers=4 seconds=" << 秒数 << " cap=" << 总笔数
            << " start=" << 始 << " deadline=" << 截止 << std::endl;
    std::vector<std::future<void>> 线;
    for (int i = 0; i < 4; ++i) 线.push_back(std::async(std::launch::async,写,i));
    // 中途不发屏障或检查点，观察存储工作者自身推进。
    for (int 秒 = 2; 秒 < 秒数; 秒 += 2) {
        到时(始 + 秒 * 1000000000LL);
        std::lock_guard 锁(测.门);
        测.资源("running");
    }
    for (auto& 项 : 线) 项.get();
    最终保存();

    // 保留与投递编号逐一对应的真实发号码。按码排序后与限定范围独读逐项比较。
    std::ofstream 表(测.根/"continuous.csv");
    表.exceptions(std::ios::badbit | std::ios::failbit);
    表 << "token,prepare_ns\n";
    std::sort(返回.begin(),返回.end());
    std::vector<int> 标;
    for (const auto& [编码,序] : 返回) {
        核(号.back() < 编码);
        号.push_back(编码);
        标.push_back(序);
        表 << 序 << ',' << 取材时[序] << '\n';
    }
    表.close();
    核持续(测,号,标);
    测.关(true);
    存回执(测.根/"continuous.ids",号);
}

void Verification::SteadyReplay() {
    实测 测("steadybook");
    auto 号 = 读回执(测.根/"continuous.ids",总笔数+2);
    std::ifstream 表(测.根/"continuous.csv");
    std::string 头;
    核(std::getline(表,头) && 头 == "token,prepare_ns");
    std::vector<int> 标(总笔数);
    for (auto& 序 : 标) {
        char 逗号{};
        std::int64_t 时{};
        核((表 >> 序 >> 逗号 >> 时) && 逗号 == ',' && 时 > 0);
    }
    核((表 >> std::ws).eof());
    测.持久("continuous",false);
    核持续(测,号,标);
    测.核收();
    测.关(true);
}

namespace {
void 留信(const 路径& 路) {
    核(!std::filesystem::exists(路));
    std::ofstream 信(路);
    信.exceptions(std::ios::badbit | std::ios::failbit);
    信 << GetCurrentProcessId() << '\n';
    信.close();
}
void 等信(const 路径& 路) {
    auto 截止 = 时钟::now()+std::chrono::seconds(90);
    while (!std::filesystem::exists(路)) {
        核(时钟::now()<截止);
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}
void 送组(实测& 测, 码列& 号, int 轮) {
    auto 回 = 测.写({{{新节点{端点{号[0]},轮}},
        {新字段{本片位置{0},号[1],端点{号[0]}}},
        {新字段{本片位置{0},号[1],直接值{长值(轮 == 3 ? 8*兆 : 70000+轮)}}}}},"append",轮);
    核(回.保存情况 == 保存结论::尚未确认 && 回.映射[0].父边.has_value());
    号.insert(号.end(),{码(回),*回.映射[0].父边,码(回,1),码(回,2)});
}
}
void Verification::Cutoff() {
    实测 测("cutoff");
    wchar_t 准[100]{};
    auto 长 = GetEnvironmentVariableW(L"HY_L1_INTERRUPT",准,100);
    核(长 && 长<100 && 测.根.filename() == 准);
    测.持久("restartcut",true);
    auto 点 = 测.写(多点(2));
    码列 号{码(点),码(点,1)};
    逐码核(测,点);
    测.核收();
    测.检查();
    for (int i=1;i<=2;++i) { 送组(测,号,i); 测.保存(); }
    存回执(测.根/"confirmed.ids",号);
    测.资源("confirmed");
    留信(测.根/"prepared.pid");
    等信(测.根/("verified."+std::to_string(GetCurrentProcessId())));
    送组(测,号,3);
    auto 答 = 测.量("probe",3,1,[&]{return 测.库.保存屏障({0});});
    核(答.结果状态 == 结论::屏障超时未确认);
    存回执(测.根/"visible.ids",号);
    测.资源("unconfirmed");
    留信(测.根/"unconfirmed.pid");
    // 只由外部核实该独立宿主后终止。无人接手时让宿主正常清理并报告未执行。
    std::this_thread::sleep_for(std::chrono::seconds(60));
    核(false);
}

void Verification::ResumeTail() {
    实测 测("resume");
    auto 前 = 读回执(测.根/"confirmed.ids",10);
    auto 号 = 读回执(测.根/"visible.ids",14);
    核(std::equal(前.begin(),前.end(),号.begin()));
    测.持久("restartcut",false);
    for (auto i : {0,1}) 核(测.取(种类::节点,号[i]) == 记录{节点{号[i]}});
    auto 边 = 测.查({邻接项{号[0],方向::出向,边类::父子}});
    核(边.size()==2 || 边.size()==3);
    auto 引 = 测.查({目标引用项{号[0],号[1]}});
    核(引.size()==边.size());
    for (int i=1;i<=3;++i) {
        auto k=2+(i-1)*4;
        auto& 子=号[k];
        if (i>边.size()) {
            for (int j=0;j<4;++j) {
                auto 类 = !j ? 种类::节点 : j==1 ? 种类::边 : 种类::字段;
                测.读({{{按码项{类,号[k+j]}}}},"absent",i,结论::对象未找到);
            }
            continue;
        }
        核(测.取(种类::节点,子) == 记录{节点{子}});
        核(边[i-1].全项 == 记录{外部关系{号[k+1],号[0],子,边类::父子,i}});
        核(引[i-1].全项 == 记录{字段关系{号[k+2],子,号[1],号[0]}});
        auto 值=测.查(字段(子,号[1]));
        核(值.size()==2 && 值[0].全项==引[i-1].全项);
        核(值[1].全项 == 记录{字段关系{号[k+3],子,号[1],直接值{长值(i==3 ? 8*兆 : 70000+i)}}});
    }
    测.核收();
    测.写(单项({删除项{{种类::节点,号[0]}}}),"referenced",0,结论::仍被引用);
    auto 继=测.写(多点(1),"successor");
    核(码(继)>号.back());
    逐码核(测,继);
    存回执(测.根/"successor.ids",{码(继)});
    测.保存();
    测.证据 << "confirmed_groups=2 complete_tail=" << (边.size()==3) << " successor_checked=1" << std::endl;
    测.关(true);
}

void Verification::SealMedia() {
    for (auto 路 : {"shortlog","badpage"}) {
        实测 测(路 == std::string_view("shortlog") ? "sealshort" : "sealpage");
        测.持久(路,true);
        auto 点 = 测.写(多点(2));
        逐码核(测,点);
        测.核收();
        auto 组 = 测.写(小组(码(点),码(点,1)));
        测.保存();
        逐码核(测,组);
        测.检查();
        码列 表{码(点),码(点,1)};
        for (auto& 项 : 组.映射) 表.push_back(项.编码);
        存回执(测.根/(std::string(路)+".ids"),表);
        测.关(true);
    }
}
void Verification::RejectMedia() {
    for (auto 路 : {"shortlog","badpage"}) {
        bool 短 = 路 == std::string_view("shortlog");
        实测 测(短 ? "rejectshort" : "rejectpage");
        auto 号 = 读回执(测.根/(std::string(路)+".ids"),7);
        打开请求 求{文件名(测.根/路),意图::重开,库号};
        auto 答 = 测.量("damaged",0,1,[&]{return 测.库.打开(求);});
        核(答.失败阶段 == 阶段::重开校验 && 答.结果状态 == (短 ? 结论::材料不完整 : 结论::恢复证据冲突));
        测.读({{{按码项{种类::节点,号.front()}}}},"read_closed",0,结论::未开放或已停门);
        测.写(多点(1),"write_closed",0,结论::未开放或已停门);
        测.资源("denied");
    }
}
void Verification::Exhaust() {
    实测 测("exhaust");
    测.临时(兆);
    auto 点=测.写(多点(2));
    auto 宿=码(点), 键=码(点,1);
    码列 号;
    for (unsigned i=0;i<64;++i) {
        发布请求 求{单项({新字段{宿,键,直接值{长值(32768+i)}}})};
        auto 回=测.量("fill",i,1,[&]{return 测.库.发布(求);});
        if (回.结果状态 == 结论::已发表) 号.push_back(码(回));
        else {
            核(回.结果状态==结论::资源失败 && 回.发表情况==确定性::未发表 && 回.映射.empty());
            break;
        }
    }
    核(!号.empty() && 号.size()<64);
    auto 列=测.查(字段(宿,键));
    核(列.size()==号.size());
    for (std::size_t i=0;i<号.size();++i)
        核(列[i].全项==记录{字段关系{号[i],宿,键,直接值{长值(32768+i)}}});
    测.证据 << "confirmed_after_reject=" << 号.size() << std::endl;
    测.关();
}

namespace {
std::string 轮值(unsigned 轮,unsigned 位) {
    auto 文 = std::to_string(轮)+"-"+std::to_string(位);
    文.resize(兆,static_cast<char>('A'+轮%26));
    return 文;
}
constexpr unsigned 轮数 = 34;
void 核轮(实测& 测,const 码列& 号) {
    auto 范=字段(号[0],号[1]);
    范.只取身份=true;
    测.判({相等项{范,码列(号.begin()+2,号.end())}},结论::核对成立);
    for (unsigned i=0;i<64;++i) {
        const auto& 项=号[i+2];
        核(测.取(种类::字段,项)==记录{字段关系{项,号[0],号[1],直接值{轮值(轮数,i)}}});
    }
}
void 跨写整读(实测& 测,const 码列& 号,unsigned 轮,std::promise<void>& 就绪) {
    auto 范=字段(号[0],号[1]);
    范.只取身份=true;
    读取请求 求;
    // 首尾同一字段及中间各次范围均在一次公开读取内，取原值和每次的全部身份。
    求.项.push_back({按码项{种类::字段,号[2]}});
    for (int i=0;i<12;++i) 求.项.push_back(范);
    求.项.push_back({按码项{种类::字段,号[2]}});
    就绪.set_value();
    auto 答=测.读(std::move(求),"long_read",轮);
    auto& 首=答.逐项.front().at(0);
    核(首.全项==答.逐项.back().at(0).全项);
    bool 原轮=首.全项==记录{字段关系{号[2],号[0],号[1],直接值{轮值(轮-1,0)}}};
    核(原轮 || 首.全项==记录{字段关系{号[2],号[0],号[1],直接值{轮值(轮,0)}}});
    for (int i=1;i<=12;++i) {
        核(答.逐项[i].size()==64);
        for (int j=0;j<64;++j) 核(答.逐项[i][j].编码==号[j+2]);
    }
    测.证据 << "during=" << 轮 << " first_and_last=" << (原轮 ? 轮-1 : 轮) << " exact_ids=768" << std::endl;
}
}
void Verification::CycleWrite() {
    实测 测("rotation");
    测.持久("reuse",true,48*兆);
    auto 对=测.写(多点(2));
    码列 号{码(对),码(对,1)};
    逐码核(测,对);
    测.核收();
    for (unsigned 轮=1;轮<=轮数;++轮) {
        std::promise<void> 就绪;
        std::future<void> 阅读;
        if (轮==16 || 轮==32 || 轮==33) {
            auto 信=就绪.get_future();
            阅读=std::async(std::launch::async,[&]{跨写整读(测,号,轮,就绪);});
            核(信.wait_for(std::chrono::seconds(30))==std::future_status::ready);
        }
        for (unsigned i=0;i<64;i+=4) {
            变化组 组;
            for (unsigned j=i;j<i+4;++j) {
                直接值 值{轮值(轮,j)};
                if (轮==1) 组.项.push_back({新字段{号[0],号[1],std::move(值)}});
                else 组.项.push_back({改字段{号[j+2],std::move(值)}});
            }
            auto 回=测.写(std::move(组),"replace_mib",轮);
            for (unsigned j=0;j<4;++j) {
                if (轮==1) 号.push_back(码(回,j));
                else 核(码(回,j)==号[i+j+2]);
            }
            if (i%16==12) { 测.保存(); 测.检查(); }
        }
        if (阅读.valid()) 阅读.get();
        测.资源("cycle");
        if (轮==18 || 轮==轮数) {
            wchar_t 开关[100]{};
            auto 长=GetEnvironmentVariableW(L"HY_L1_OBSERVE",开关,100);
            if (长 && 长<100 && 测.根.filename()==开关) {
                留信(测.根/("sealed"+std::to_string(轮)+".pid"));
                等信(测.根/("observed"+std::to_string(轮)));
            }
        }
    }
    核轮(测,号);
    测.关(true);
    存回执(测.根/"rotation.ids",号);
}
void Verification::AfterRotate() {
    实测 测("rotated");
    auto 号=读回执(测.根/"rotation.ids",66);
    测.持久("reuse",false,48*兆);
    核轮(测,号);
    测.核收();
    核(码(测.写(多点(1),"successor"))>号.back());
    测.关(true);
}

void Verification::SparseWindow() {
    for (unsigned 间隔 : {1u,2048u}) {
        实测 测(间隔 == 1 ? "dense" : "sparse");
        测.临时();
        auto 点=测.写(多点(2));
        auto 主=码(点),键=码(点,1);
        码列 号;
        for (unsigned i=0;i<128;++i) {
            if (间隔>1) {
                auto 空隙=测.写(多点(间隔-1),"allocate",间隔);
                变化组 清;
                for (const auto& 项 : 空隙.映射) 清.项.push_back({删除项{{种类::节点,项.编码}}});
                测.写(std::move(清),"detach",间隔);
            }
            auto 写=测.写(单项({新字段{主,键,整(i)}}),"insert",间隔);
            if (!号.empty()) 核(码(写)==编码器::扩展界(号.back(),间隔));
            号.push_back(码(写));
        }
        存回执(测.根/(间隔==1 ? "dense.ids" : "sparse.ids"),号);
        auto 范=字段(主,键);
        for (unsigned i=0;i<256;++i) {
            auto j=(i*41)%号.size();
            核(测.取(种类::字段,号[j])==记录{字段关系{号[j],主,键,整(j)}});
            auto 列=测.查(范,"ordered",间隔);
            核(列.size()==号.size());
            for (unsigned k=0;k<列.size();++k) 核(列[k].编码==号[k]);
        }
        // 多字值只作窗口边界。让低字和首个真实记录相等，截断会改变返回集合。
        字节串 原;
        编码器::编码写出(原,号.front());
        核(原.size()==9 && 原.front()==1);
        std::optional<续键> 旧;
        for (unsigned 宽 : {2u,3u,128u}) {
            // 127 个全一字进位后，规范长度自身也要跨字节。
            字节串 全一(1+8*(宽-1),255);
            全一[0]=static_cast<std::uint8_t>(宽-1);
            字节段 前(全一);
            auto 界=编码器::扩展界(编码器::编码读入(前),1);
            核(前.empty());
            字节串 文;
            编码器::编码写出(文,界);
            核(文.size()==8*宽+(宽<128 ? 1 : 2));
            std::copy(原.begin()+1,原.end(),文.end()-8);
            字节段 读(文);
            auto 大=编码器::编码读入(读);
            核(读.empty() && 大>号.back() && 大>界);
            窗口 批{256,10000,256*兆,64,兆};
            批.上界=大;
            if (旧) {
                批.上次=旧;
                测.读({{范},批},"wrong_window",宽,结论::入口非法);
                批.上次.reset();
            }
            auto 首=测.读({{范},批},"wide_upper",宽,结论::批已推进);
            核(首.批 && 首.批->末键 && 首.逐项[0].size()==64);
            旧=批.上次=首.批->末键;
            批.返回项=128;
            auto 末=测.读({{范},批},"wide_continue",宽,结论::批已到末端);
            核(末.逐项[0].size()==64);
            for (unsigned j=0;j<64;++j)
                核(首.逐项[0][j].编码==号[j] && 末.逐项[0][j].编码==号[64+j]);
            批.上次.reset();
            批.上界.reset();
            批.下界=大;
            核(测.读({{范},批},"wide_lower",宽,结论::批已到末端).逐项[0].empty());
        }
        测.资源("checked");
        测.关();
    }
}
void Verification::BootPending() {
    实测 测("pending");
    测.持久("unaccepted",true);
    auto 首=测.写(多点(2));
    逐码核(测,首);
    核(首.保存情况==保存结论::已确认);
    核(测.量("no_accept",0,1,[&]{return 测.库.关闭({});}).结果状态==结论::未开放或已停门);
    测.资源("no_accept");
}
void Verification::PendingDenied() {
    实测 测("denied");
    打开请求 求{文件名(测.根/"unaccepted"),意图::重开,库号};
    核(测.量("pending",0,1,[&]{return 测.库.打开(求);}).结果状态==结论::材料不完整);
    测.写(多点(1),"blocked",0,结论::未开放或已停门);
    测.资源("guarded");
}

void Verification::SmallArchive() {
    实测 测("framewriter");
    测.持久("compact",true,32*兆);
    auto 点=测.写(多点(4205),"batch_nodes");
    核(点.保存情况==保存结论::已确认);
    码列 表;
    for (const auto& 项 : 点.映射) 表.push_back(项.编码);
    存回执(测.根/"compact.ids",表);
    测.核收();
    测.关(true);
}
void Verification::MinimumFrames() {
    实测 测("framereader");
    auto 号=读回执(测.根/"compact.ids",4205);
    测.持久("compact",false,73*16384);
    for (const auto& 项 : 号) 核(测.取(种类::节点,项)==记录{节点{项}});
    测.核收();
    测.关(true);
}

// 两份独立片段一次发表。独读超额后只保留原回执、放宽读预算核实，不重复发布。
void Verification::ReferenceBudget() {
    实测 测("refbudget");
    测.持久("bounded",true,兆);
    auto 初 = 测.写(多点(4));
    逐码核(测,初);
    测.核收();
    const auto 甲=码(初), 甲键=码(初,1), 乙=码(初,2), 乙键=码(初,3);
    auto 片 = [&](直接值 值, unsigned 序) {
        封存请求 求{单项({新字段{甲,甲键,std::move(值)}})};
        auto 回=测.量("prepare",序,1,[&]{return 测.库.封存(求);});
        核(回.结果状态==结论::已封存 && 回.已封);
        return *回.已封;
    };
    发布请求 求{std::vector<片段>{片(std::string(512*1024,'a'),0),片(整(17),1)}};
    auto 联=测.量("joint",0,2,[&]{return 测.库.发布(求);});
    核(联.结果状态==结论::已发表 && 联.发表情况==确定性::已发表 && 联.映射.size()==2);
    读取项 域{闭包项{甲}};
    auto 缺=测.读({{域},窗口{4,4096,16*兆,4,1}},"closure_bytes",0,结论::资源失败);
    核(缺.失败阶段==阶段::取材 && 缺.逐项.empty() && !缺.批 && 缺.位置==0);
    auto 核联发 = [&] {
        auto 组=测.查(域,"closure_full");
        核(组.size()==2);
        for (unsigned i=0;i<2;++i)
            核(组[i].依据==来源::宿主 && 组[i].编码==码(联,i) && 组[i].全项==联.映射[i].后值);
        核(码(联)!=码(联,1));
    };
    核联发();
    测.检查();
    auto 见证 = [&](const 稳定码& 点,unsigned 序,const 发布结果* 原) {
        核对请求 查{被引用项{点}};
        auto 回=测.量("refcheck",序,1,[&]{return 测.库.核对(查);});
        测.证据 << "check=" << 序 << " status=" << unsigned(回.结果状态)
                << " witness=" << bool(回.见证) << std::endl;
        if (原) {
            核(回.结果状态==结论::核对成立 && 回.见证 && 回.见证->依据==来源::宿主);
            核(回.见证->编码==码(*原) && 回.见证->全项==原->映射[0].后值);
        } else 核(回.结果状态==结论::资源失败 && 回.失败阶段==阶段::取材 && !回.见证);
    };
    见证(甲,0,&联);
    // 1 MiB 配额可驻留 896 KiB。两个长字段单独可读，合计过界。
    // 日志保存后，乙叶在检查点前仍不可换出。访问甲需从介质重新取得长原件。
    auto 新=测.写(单项({新字段{乙,乙键,直接值{std::string(448*1024,'b')}}}),"other_leaf");
    测.保存();
    见证(甲,1,nullptr);
    见证(乙,2,&新);
    测.检查();
    见证(甲,3,&联);
    核联发();
    逐码核(测,新);
    测.证据 << "one joint publish, two original fields after read failure; both long values checked\n";
    测.关(true);
}

void Verification::CrossScope() {
    实测 测("crossscope");
    测.临时();
    auto 点=测.写(多点(10));
    const auto 左=码(点), 右=码(点,1), 空=码(点,2), 左中=码(点,3), 右中=码(点,4);
    const auto 甲=码(点,5), 乙=码(点,6), 共=码(点,7), 指=码(点,8), 值=码(点,9);
    auto 批=测.写({{{新边{左,左中,边类::父子,11}}, {新边{右,右中,边类::父子,11}},
                     {新边{左中,甲,边类::父子,2}}, {新边{右中,乙,边类::父子,3}},
                     {新字段{甲,指,端点{共}}}, {新字段{乙,指,端点{共}}},
                     {新字段{甲,值,整(4)}}, {新字段{甲,值,整(8)}},
                     {新字段{乙,值,整(4)}}, {新字段{乙,值,整(6)}}, {新字段{乙,值,整(8)}},
                     {新字段{共,值,整(6)}}, {新字段{甲,共,整(4)}},
                     {新边{共,乙,边类::兄弟,2}}, {新边{甲,共,边类::兄弟,3}},
                     {新边{左,共,边类::父子,12}}}}, "chains");
    // 同根同时取得每个起点、跨链投影与引用目标的全部角色。
    读取项 投{固定投影项{{左,右,空},{空,右,左},边类::父子,11,指}};
    读取项 反{目标引用项{共,指}};
    auto 联=测.读({{直子(左,11),直子(右,11),直子(空,11),投,反,{闭包项{共}}}},"roles");
    const auto& 组=联.逐项;
    核(组[0].size()==1 && 组[0][0].对应节点==左中 && 组[1].size()==1 &&
       组[1][0].对应节点==右中 && 组[2].empty());
    auto 验=[&](const std::vector<命中>& 列,unsigned i,来源 从){
        auto 位=std::find_if(列.begin(),列.end(),[&](const 命中& 项){return 项.编码==码(批,i);});
        核(位!=列.end() && 位->依据==从 && 位->全项==批.映射[i].后值);
    };
    核(组[3].size()==9 && 组[4].size()==2 && 组[5].size()==7);
    for (unsigned i=0;i<3;++i)
        核(std::count_if(组[3].begin(),组[3].end(),[&](const 命中& 项){
            return 项.编码==码(点,i) && 项.全项==点.映射[i].后值 && 项.依据==来源::本项;})==1);
    for (unsigned i=0;i<2;++i) {
        验(组[3],i,来源::首跳);
        验(组[3],i+2,来源::中间);
        验(组[3],i+4,来源::投影);
        验(组[4],i+4,来源::引用);
        验(组[5],i+4,来源::引用);
    }
    验(组[5],11,来源::宿主);
    验(组[5],12,来源::字段键);
    验(组[5],13,来源::源);
    验(组[5],14,来源::目标);
    验(组[5],15,来源::目标);
    // 甲的 4 和 8 分别满足上下界，不能合为一条落在 [5,7] 的记录。
    auto 之间=[&](const 稳定码& 宿主){
        return 读取项{宿主字段项{宿主,值,整数区间{5,7,true,true}}};
    };
    auto 两界=反;
    两界.同宿主={{值,整数区间{5,{},true,false}},{值,整数区间{{},7,false,true}}};
    auto 同条=反;
    同条.同宿主={{值,整数区间{5,7,true,true}}};
    auto 比=测.读({{之间(甲),之间(乙),两界,同条}},"intersections");
    const auto& 列=比.逐项;
    核(列[0].empty() && 列[1].size()==1 && 列[2].size()==2 && 列[3].size()==1);
    验(列[1],9,来源::宿主);
    验(列[2],4,来源::引用);
    验(列[2],5,来源::引用);
    验(列[3],5,来源::引用);
    for (const auto& 项:列[2]) {
        std::multiset<稳定码> 实;
        for (const auto& 条:项.条件项) {
            核(条.宿主==项.对应节点 && 条.键==值);
            实.insert(条.编码);
        }
        if (项.对应节点==甲) 核(实==std::multiset<稳定码>{码(批,6),码(批,7)});
        else 核(项.对应节点==乙 && 实==std::multiset<稳定码>{码(批,8),码(批,9),码(批,9),码(批,10)});
    }
    核(列[3][0].条件项.size()==1 && 列[3][0].条件项[0].编码==码(批,9));
    测.证据 << "paths=2 empty=1 projection=" << 组[3].size() << " closure=" << 组[5].size()
            << " same_host=" << 列[2].size() << " same_record=" << 列[3].size() << '\n';
    测.关();
}

void Verification::MigrationRace() {
    实测 测("migration");
    测.临时();
    unsigned 迁成{};
    for (unsigned 轮=0;轮<64;++轮) {
        auto 点=测.写(多点(4),"endpoints",轮);
        auto 原=码(点), 目=码(点,1), 甲=码(点,2), 乙=码(点,3);
        auto 旧=测.写(单项({新边{原,甲,边类::父子,1}}),"source",轮);
        auto 边=码(旧);
        auto 迁=单项({改边{边,{目,甲,边类::父子,1}},true,true});
        迁.前提.push_back(*旧.映射[0].后值);
        auto 添=单项({新边{目,乙,边类::父子,1}});
        集合要求 空{直子(目),std::vector<std::uint64_t>{},true};
        迁.前提.push_back(空);
        添.前提.push_back(空);
        核(测.查(空.范围,"before",轮).empty());
        std::barrier 齐(2);
        auto 尝试=[&](bool 换) {
            发布请求 求{换 ? std::move(迁) : std::move(添)};
            齐.arrive_and_wait();
            return 测.量(换 ? "move" : "insert",轮,1,[&]{return 测.库.发布(求);});
        };
        bool 先=轮%2==0;
        auto 线程=std::async(std::launch::async,尝试,先);
        auto 本=尝试(!先);
        auto 另=线程.get();
        const auto& 改=先 ? 另 : 本;
        const auto& 加=先 ? 本 : 另;
        bool 成=改.结果状态==结论::已发表;
        迁成+=成;
        const auto& 胜=成 ? 改 : 加;
        const auto& 拒=成 ? 加 : 改;
        核(胜.结果状态==结论::已发表 && 胜.发表情况==确定性::已发表 && 胜.映射.size()==1);
        核(拒.结果状态==结论::必要前提变化 && 拒.发表情况==确定性::未发表 && 拒.映射.empty());
        核((码(胜)==边)==成);
        if (成) 核(改.映射[0].前值==旧.映射[0].后值);
        auto 入=[](稳定码 子){return 读取项{邻接项{子,方向::入向,边类::父子,1}};};
        auto 读=测.读({{直子(原),直子(目),入(甲),入(乙),{按码项{种类::边,边}}}},"after",轮);
        const auto& 组=读.逐项;
        核(组[1].size()==1 && 组[1][0].全项==胜.映射[0].后值 && 组[1][0].对应节点==(成 ? 甲 : 乙));
        核(组[2].size()==1 && 组[2][0].编码==边 && 组[2][0].对应节点==(成 ? 目 : 原));
        核(组[4].size()==1 && 组[4][0].全项==组[2][0].全项);
        if (成) 核(组[0].empty() && 组[3].empty() && 组[2][0].全项==组[1][0].全项);
        else 核(组[0].size()==1 && 组[0][0].全项==旧.映射[0].后值 && 组[3].size()==1 &&
                组[3][0].全项==组[1][0].全项 && 组[3][0].对应节点==目);
    }
    测.证据 << "move=" << 迁成 << " insert=" << (64-迁成) << " changed=64 exact_read=64\n";
    测.关();
}
}
