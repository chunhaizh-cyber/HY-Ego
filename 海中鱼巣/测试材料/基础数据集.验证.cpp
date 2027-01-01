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
struct 负载 {
    unsigned 并发{}, 序{};
    int 目标{-1};
    std::int64_t 准备{}, 备妥{};
};

std::string 回执码(const 稳定码& 码值) {
    constexpr char 数字[]="0123456789abcdef";
    字节串 原;
    编码器::编码写出(原,码值);
    std::string 文;
    文.reserve(原.size()*2);
    for (auto 字节:原) {
        文.push_back(数字[字节>>4]);
        文.push_back(数字[字节&15]);
    }
    return 文;
}

struct 实测 {
    路径 根 = 本轮();
    std::mutex 门;
    std::ofstream 样本, 证据, 回填账;
    std::optional<稳定码> 原根;
    const bool 详记;
    explicit 实测(const char* 名, bool 新组 = false) : 详记(新组) {
        if (详记) 核(根.filename().wstring().starts_with(L"L1-02-"));
        const auto 目录 = 根 / (std::string(名) + "-" + std::to_string(GetCurrentProcessId()));
        核(std::filesystem::create_directory(目录));
        for (auto* 出 : {&样本, &证据}) 出->exceptions(std::ios::badbit | std::ios::failbit);
        样本.open(目录 / "calls.csv");
        证据.open(目录 / "checks.txt");
        if (详记) {
            回填账.exceptions(std::ios::badbit | std::ios::failbit);
            回填账.open(目录 / "mapping.csv");
            回填账 << "tid,start_ns,label,segment,index,code_hex,parent_edge_hex,changed\n";
        }
        样本 << "tid,label,scale,items,due_ns,start_ns,end_ns,status,stage,hits,checked,pages,out_bytes";
        if (详记) 样本 << ",read_bytes,delivered,at_end,cursor,threads,iteration,expected,prepare_ns,ready_ns";
        样本 << '\n';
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
        if (详记) 回填账.flush();
    }
    template<class 调用> auto 量(const char* 名, std::uint64_t 档, std::uint64_t 数, 调用&& 做,
        std::int64_t 计划 = 0, 负载 档案 = {}) {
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
             << ',' << 命中数 << ',' << 已查 << ',' << 页数 << ',' << 输出;
        if (详记) {
            const 进度* 批 = nullptr;
            if constexpr (std::is_same_v<decltype(回), 读取结果>) if (回.批) 批 = &*回.批;
            if (批) 样本 << ',' << 批->读字节 << ',' << 批->已交 << ',' << 批->到末端 << ',' << 批->末键.has_value();
            else 样本 << ",,,,";
            样本 << ',' << 档案.并发 << ',' << 档案.序 << ',' << 档案.目标 << ',' << 档案.准备 << ',' << 档案.备妥;
            if constexpr (std::is_same_v<decltype(回), 发布结果>) {
                for (const auto& 项 : 回.映射) {
                    回填账 << GetCurrentThreadId() << ',' << 起 << ',' << 名 << ',' << 项.片序 << ',' << 项.项序
                           << ',' << 回执码(项.编码) << ',';
                    if (项.父边) 回填账 << 回执码(*项.父边);
                    回填账 << ',' << 项.有变化 << '\n';
                }
            } else if constexpr (std::is_same_v<decltype(回), 打开结果>) {
                if (回.入口根) 证据 << "returned_root_hex=" << 回执码(*回.入口根) << std::endl;
            }
        }
        样本 << '\n';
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
        核(答.结果状态 == 结论::已打开 && !答.入口根);
    }
    打开请求 持久(const char* 名, bool 新建, std::uint64_t 页额 = 256 * 兆, std::uint64_t 组额 = 4096) {
        打开请求 求{文件名(根 / 名), 新建 ? 意图::首建 : 意图::重开, 库号, 页额, 64 * 兆, 组额};
        auto 答 = 量(新建 ? "create" : "reopen", 页额, 1, [&] { return 库.打开(求); });
        核(答.结果状态 == 结论::已打开 && 答.原库 == 库号 && 答.已核收 != 新建);
        核(答.入口根.has_value() == !新建);
        原根 = 答.入口根;
        return 求;
    }
    void 核收(稳定码 装配根) {
        if (原根) 核(*原根 == 装配根);
        const auto& 入口 = 原根 ? *原根 : 装配根;
        核(取(种类::节点,入口) == 记录{节点{入口}});
        if (详记) 证据 << "requested_root_hex=" << 回执码(入口) << std::endl;
        核(量("accept", 0, 1, [&] { return 库.核收引导({库号, true, 入口}); }).结果状态 == 结论::已核收);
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

void Verification::DecimalCode() {
    实测 测("decimal");
    auto 往返 = [&](const 稳定码& 原, std::string_view 文) {
        const auto 文本 = 原.转十进制();
        核(std::get<std::string>(文本) == 文);
        const auto 解析 = 稳定码::解析十进制(文);
        核(std::get<稳定码>(解析) == 原);
        核(std::get<std::string>(std::get<稳定码>(解析).转十进制(文.size())) == 文);
        核(std::get<稳定码>(稳定码::解析十进制(std::get<std::string>(文本), 文.size())) == 原);
        核(std::get<结论>(原.转十进制(文.size() - 1)) == 结论::资源失败);
        核(std::get<结论>(稳定码::解析十进制(文, 文.size() - 1)) == 结论::资源失败);
        测.证据 << "exact/budget digits=" << 文.size() << " value=" << 文 << '\n';
    };
    auto 满 = 编码器::扩展界({}, UINT64_MAX);
    auto 双 = 编码器::扩展界(满, 1);
    往返(编码器::扩展界({}, 1), "1");
    往返(满, "18446744073709551615");
    往返(双, "18446744073709551616");
    往返(编码器::扩展界(双, 1), "18446744073709551617");

    // 沿原纯值二进制合同独立取得对照；不建立或伪造数据集对象。
    auto 核字列 = [&](const 字节串& 内容, std::string_view 文) {
        字节串 串;
        编码器::编码写出(串, static_cast<std::uint64_t>(内容.size() / 8));
        串.insert(串.end(), 内容.begin(), 内容.end());
        字节段 读(串);
        auto 原 = 编码器::编码读入(读);
        核(读.empty());
        往返(原, 文);
    };
    核字列(字节串(16, 255), "340282366920938463463374607431768211455");
    字节串 三字(24);
    三字[7] = 1;
    核字列(三字, "340282366920938463463374607431768211456");
    三字.back() = 7;
    核字列(三字, "340282366920938463463374607431768211463");
    // 用逐位十进制加倍独立求 2^4096。高字到低字之间保留 63 个零字。
    std::string 长文 = "1";
    for (int 次 = 0; 次 < 4096; ++次) {
        int 进 = 0;
        for (auto 位 = 长文.rbegin(); 位 != 长文.rend(); ++位) {
            const int 数 = 2 * (*位 - '0') + 进;
            *位 = static_cast<char>('0' + 数 % 10);
            进 = 数 / 10;
        }
        if (进) 长文.insert(长文.begin(), '1');
    }
    字节串 长值(65 * 8);
    长值[7] = 1;
    核字列(长值, 长文);
    字节串 混合;
    for (const auto 字 : {0xffffffffffffffffull, 0x123456789abcdef0ull, 0x0000000000000000ull, 0x8000000000000000ull,
                          0x0102030405060708ull, 0xffffffffffffffffull, 0x0000000000000000ull, 0xdeadbeef12345678ull}) {
        for (int 位 = 56; 位 >= 0; 位 -= 8) 混合.push_back(static_cast<std::uint8_t>(字 >> 位));
    }
    核字列(混合, "134078079299425970988988725831934823929160644350728820020692560016405989320871"
                 "05271274900401282938854947975908991787788375296688329487699577928218490197624");
    // 整组零、跨组余数和十进制长度边界。
    for (const auto 位 : {20, 21, 26, 27, 28, 36, 53, 128, 256, 999}) {
        for (const auto& 文 : {std::string(位, '9'), "1" + std::string(位, '0')}) {
            auto 复 = 稳定码::解析十进制(文);
            核(std::get<std::string>(std::get<稳定码>(复).转十进制()) == 文);
        }
    }
    核(std::get<结论>(稳定码{}.转十进制()) == 结论::空编码);
    核(std::get<结论>(稳定码::解析十进制("0")) == 结论::空编码);
    核(std::get<结论>(稳定码::解析十进制("00", 1)) == 结论::资源失败);
    const std::string_view 非法[] = {"", "00", "01", "-1", "+1", " 1", "1 ", "1\n", "1.0", "1e2", "0x10",
        "１２", "1a", "18446744073709551616a", {"1\0", 2}, {"\0", 1}, {"9\xff", 2}};
    for (auto 文 : 非法) 核(std::get<结论>(稳定码::解析十进制(文)) == 结论::入口非法);
    测.证据 << "decimal groups=20 invalid=" << std::size(非法)
            << " empty-code=2 budget-priority=1" << std::endl;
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
    测.核收(码(初,1));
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
    测.核收(号[1]);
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
    测.核收(号[1]);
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
    测.核收(码(基,1));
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
    测.核收(号[1]);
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
    测.核收(码(对,1));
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
    测.核收(号[1]);
    测.证据 << "restored_ids=" << 全部.size() << " checked_values=1024" << std::endl;
    测.关(true);
}

namespace {
void 投递对照(const char* 名, const char* 路, std::uint64_t 槽数) {
    实测 测(名);
    测.持久(路,true,256*兆,槽数);
    auto 基 = 测.写(多点(2));
    逐码核(测,基); 测.核收(码(基,1));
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
        测.核收(号[1]);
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
    测.核收(码(基,1));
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
    测.核收(号[1]);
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
    测.核收(号[1]);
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
    测.核收(号[1]);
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
        测.核收(码(点,1));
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
    测.核收(号[1]);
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
    测.核收(号[1]);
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
    auto 答=测.量("pending",0,1,[&]{return 测.库.打开(求);});
    核(答.结果状态==结论::材料不完整 && 答.失败阶段==阶段::重开校验 && !答.入口根);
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
    测.核收(码(点,1));
    测.关(true);
}
void Verification::MinimumFrames() {
    实测 测("framereader");
    auto 号=读回执(测.根/"compact.ids",4205);
    测.持久("compact",false,73*16384);
    for (const auto& 项 : 号) 核(测.取(种类::节点,项)==记录{节点{项}});
    测.核收(号[1]);
    测.关(true);
}

// 两份独立片段一次发表。独读超额后只保留原回执、放宽读预算核实，不重复发布。
void Verification::ReferenceBudget() {
    实测 测("refbudget");
    测.持久("bounded",true,兆);
    auto 初 = 测.写(多点(4));
    逐码核(测,初);
    测.核收(码(初,1));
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

namespace {
读取项 等值域(const 稳定码& 键, 直接值 值, bool 严格=true) {
    return {逆查项{键,字段内容{std::move(值)},严格}};
}
集合要求 空且唯一(读取项 域) {
    域.只取身份=true;
    return {std::move(域),码列{},true};
}
片段 封片(实测& 测, 变化组 组) {
    封存请求 求{std::move(组)};
    auto 回=测.量("seal",0,求.输入.项.size(),[&]{return 测.库.封存(求);});
    核(回.结果状态==结论::已封存 && 回.已封);
    return *回.已封;
}
void 核拒绝(const 发布结果& 回,结论 状态) {
    核(回.结果状态==状态 && 回.发表情况==确定性::未发表 && 回.映射.empty());
}
void 拒核(实测& 测,const 稳定码& 点,结论 预期,bool 核过=true) {
    auto 答=测.量("reject_root",static_cast<unsigned>(预期),1,
        [&]{return 测.库.核收引导({库号,核过,点});});
    核(答.结果状态==预期 && 答.失败阶段==阶段::核收);
}
void 核等值(const 命中& 项,稳定码 码值,稳定码 主,稳定码 键,const 直接值& 值) {
    核(项.编码==码值 && 项.依据==来源::字段键 && 项.对应节点==主 &&
        项.全项==记录{字段关系{码值,主,键,值}});
}
void 核单值(实测& 测,稳定码 键,const 直接值& 值,稳定码 码值,稳定码 主) {
    auto 列=测.查(等值域(键,值),"one_value");
    核(列.size()==1);
    核等值(列.front(),码值,主,键,值);
}
// 同库读取从打开结果沿正式父子关系取得键，不以首建回执作为定位参数。
稳定码 入口下键(实测& 测,稳定码 根码) {
    核(测.取(种类::节点,根码)==记录{节点{根码}});
    auto 子=测.查(直子(根码,17),"entry_path");
    核(子.size()==1 && 子[0].对应节点 && 子[0].依据==来源::源);
    auto 键=*子[0].对应节点;
    核(子[0].全项==记录{外部关系{子[0].编码,根码,键,边类::父子,17}});
    核(测.取(种类::节点,键)==记录{节点{键}});
    return 键;
}
constexpr unsigned 长列数=160;
constexpr auto 入口预算=8*兆;
std::string 跨页值(unsigned i) {
    std::string 文(65536,'z');
    文[0]=static_cast<char>(i);
    文.back()=static_cast<char>(255-i);
    return 文;
}
void 核跨页(实测& 测,稳定码 键,稳定码 主,const 码列& 号) {
    核(号.size()==长列数);
    for (unsigned i=0;i<长列数;++i) {
        const auto 位=(i*43)%长列数;
        核单值(测,键,跨页值(位),号[位],主);
    }
}
void 核读限额(实测& 测,const 读取项& 域,窗口 限,const char* 名) {
    auto 回=测.读({{域},限},名,0,结论::资源失败);
    核(回.失败阶段==阶段::取材 && !回.批 && 回.逐项.empty());
}
void 入口同读(实测& 测,稳定码 键,稳定码 主,稳定码 项,稳定码 目标,unsigned 批) {
    读取项 引{目标引用项{目标,键}};
    读取项 全{逆查项{键,整数区间{-2,-1,true,true}}};
    读取请求 求{{{按码项{种类::字段,项}},等值域(键,整(-1)),等值域(键,整(-2)),引,全,字段(主,键)}};
    // 区间按普通键消费，随长材料增多会查完整键，仅在每批做必要对照。
    for (unsigned 轮=0;轮<4;++轮) {
        auto 回=测.读(求,"snapshot",批);
        auto& 组=回.逐项;
        核(组[0].size()==1 && 组[0][0].全项 && 组[5].size()==1 &&
            组[5][0].全项==组[0][0].全项);
        const auto& 值=std::get<字段关系>(*组[0][0].全项);
        核(值.编码==项 && 值.宿主==主 && 值.键==键);
        auto 槽=值.内容==字段内容{整(-1)} ? 1u : 值.内容==字段内容{整(-2)} ? 2u : 3u;
        if (槽==3) 核(值.内容==字段内容{目标});
        for (auto i : {1u,2u,3u,4u}) {
            bool 有=i==槽 || (i==4 && 槽!=3);
            核(组[i].size()==(有 ? 1u : 0u));
            if (有) 核(组[i][0].全项==组[0][0].全项);
        }
    }
}
}

void Verification::EntryStore() {
    实测 测("entry",true);
    测.持久("anchor",true,入口预算);
    // 唯一绑定不依赖创建顺序。首个节点留作字段宿主，入口独立无边。
    auto 点=测.写({{{新节点{}},{新节点{}},{新节点{{},0,true}},{新节点{}},
                    {新节点{}},{新字段{本片位置{0},本片位置{2},整(7)}}}},"assembly");
    核(点.保存情况==保存结论::已确认);
    auto 主=码(点),根码=码(点,1),键=码(点,2),可删=码(点,3),变主=码(点,4),原=码(点,5);
    测.写(单项({删除项{{种类::节点,可删}}}),"drop_before_accept");
    测.读({{{按码项{种类::节点,可删}}}},"gone_before_accept",0,结论::对象未找到);
    核单值(测,键,整(7),原,主);
    拒核(测,根码,结论::入口非法,false);
    拒核(测,{},结论::空编码);
    拒核(测,原,结论::对象类别不符);
    拒核(测,可删,结论::对象未找到);
    测.核收(根码);
    拒核(测,根码,结论::入口非法);
    auto 无引=测.量("unreferenced",0,1,[&]{return 测.库.核对({被引用项{根码}});});
    核(无引.结果状态==结论::核对不成立 && !无引.见证);
    变化项 删根{删除项{{种类::节点,根码}}};
    auto 拒=测.写(单项(删根),"drop_root",0,结论::仍被引用);
    核拒绝(拒,结论::仍被引用);
    核(!拒.诊断.empty());
    auto 接=测.写({{{新边{根码,键,边类::父子,17}},{新节点{主,18}},
                    {新字段{变主,键,整(-1)}},{新字段{主,键,整(8)}}}},"connect");
    auto 边=码(接),普通=码(接,1),变=码(接,2),旧=码(接,3);
    核(接.映射[1].父边.has_value());
    变化项 拆{删除项{{种类::边,边}}};
    核拒绝(测.写({{拆,删根}},"drop_connected",0,结论::仍被引用),结论::仍被引用);
    核(入口下键(测,根码)==键);
    发布请求 两片{std::vector<片段>{封片(测,单项(拆)),封片(测,单项(删根))}};
    核拒绝(测.量("drop_sealed",0,2,[&]{return 测.库.发布(两片);}),结论::仍被引用);
    核(入口下键(测,根码)==键 && 测.取(种类::边,边)==接.映射[0].后值);
    测.写({{{删除项{{种类::边,*接.映射[1].父边}}},{删除项{{种类::节点,普通}}}}},"drop_ordinary");
    测.读({{{按码项{种类::节点,普通}}}},"ordinary_gone",0,结论::对象未找到);
    测.保存();
    测.检查();
    // 读者每次用一个根同步核对直接值、引用、键消费、宿主和主记录。
    码列 长列;
    for (unsigned 组=0;组<长列数/16;++组) {
        变化组 添;
        for (unsigned i=0;i<16;++i)
            添.项.push_back({新字段{主,键,直接值{跨页值(组*16+i)}}});
        std::barrier 齐(2);
        auto 读者=std::async(std::launch::async,[&]{齐.arrive_and_wait();入口同读(测,键,变主,变,主,组);});
        齐.arrive_and_wait();
        for (auto 内容 : {写入内容{整(-2)},写入内容{端点{主}},写入内容{整(-1)}}) {
            auto 改=测.写(单项({改字段{变,内容},true,true}),"flip",组);
            核(码(改)==变 && 改.映射[0].后值==测.取(种类::字段,变));
        }
        auto 载=测.写(std::move(添),"overflow",组);
        for (auto& 变更:载.映射) 长列.push_back(变更.编码);
        测.保存();
        测.检查();
        读者.get();
    }
    核跨页(测,键,主,长列);
    核读限额(测,等值域(键,跨页值(0)),窗口{8,1,16384,8,兆},"page_limit");
    // 区分取材窗口不足与真实单次写工作集超过页框，失败组不得留下改值。
    核拒绝(测.写(单项({改字段{原,直接值{std::string(入口预算+兆,'q')}}}),"large_working_set",0,
                   结论::资源失败),结论::资源失败);
    核单值(测,键,整(7),原,主);
    auto 封=封片(测,{{{改字段{原,整(9)},true,true},{删除项{{种类::字段,旧}}}}});
    发布请求 终{std::vector<片段>{封}};
    读取请求 对照{{{按码项{种类::字段,原}},等值域(键,整(7)),等值域(键,整(8)),等值域(键,整(9)),
                  {逆查项{键,整数区间{7,9,true,true}}}}};
    std::barrier 同时(2);
    auto 末读=std::async(std::launch::async,[&]{
        同时.arrive_and_wait();
        for (unsigned i=0;i<3;++i) {
            auto 查=测.读(对照,"sealed_snapshot",i);
            auto& 组=查.逐项;
            核(组[0].size()==1);
            bool 前=组[0][0].全项==记录{字段关系{原,主,键,整(7)}};
            核(组[1].size()==(前 ? 1u : 0u) && 组[2].size()==(前 ? 1u : 0u) &&
                组[3].size()==(前 ? 0u : 1u) && 组[4].size()==(前 ? 2u : 1u));
            核等值(组[前 ? 1 : 3][0],原,主,键,整(前 ? 7 : 9));
            核(组[0][0].全项==组[前 ? 1 : 3][0].全项 && 组[0][0].全项==组[4][0].全项);
            if (前) {
                核等值(组[2][0],旧,主,键,整(8));
                核(组[2][0].全项==组[4][1].全项);
            }
        }
    });
    同时.arrive_and_wait();
    auto 回=测.量("change_drop",0,2,[&]{return 测.库.发布(终);});
    末读.get();
    核(回.结果状态==结论::已发表 && 回.映射.size()==2 && 码(回)==原 && 码(回,1)==旧);
    核单值(测,键,整(9),原,主);
    核(测.查(等值域(键,整(7))).empty() && 测.查(等值域(键,整(8))).empty());
    测.保存();
    测.关(true);
    存回执(测.根/"entry.ids",{主,根码,键,可删,变主,原,边,普通,变,旧});
    存回执(测.根/"overflow.ids",长列);
    测.证据<<"entry=nonfirst checked=160 bytes="<<长列数*65536ull<<" pid="<<GetCurrentProcessId()<<std::endl;
}

void Verification::EntryRecover() {
    实测 测("entryread",true);
    {
        新_基础数据集 错;
        打开请求 求{文件名(测.根/"anchor"),意图::重开,库号};
        求.预期库[0]^=1;
        auto 答=测.量("foreign",0,1,[&]{return 错.打开(求);});
        核(答.结果状态==结论::库身份不符 && 答.失败阶段==阶段::重开校验 && !答.入口根);
    }
    测.持久("anchor",false,入口预算);
    auto 根码=测.原根.value();
    auto 键=入口下键(测,根码);
    auto 号=读回执(测.根/"entry.ids",10);
    核(根码==号[1] && 键==号[2] && 根码!=号[0]);
    核(测.取(种类::边,号[6])==记录{外部关系{号[6],根码,键,边类::父子,17}});
    核单值(测,键,整(9),号[5],号[0]);
    核单值(测,键,整(-1),号[8],号[4]);
    for (auto 值:{7,8}) 核(测.查(等值域(键,整(值))).empty());
    for (auto i:{3,7,9}) {
        按码项 缺{i==9 ? 种类::字段 : 种类::节点,号[i]};
        测.读({{{缺}}},"removed",i,结论::对象未找到);
    }
    auto 长列=读回执(测.根/"overflow.ids",长列数);
    核跨页(测,键,号[0],长列);
    拒核(测,键,结论::必要前提变化);
    核拒绝(测.写(多点(1),"early",0,结论::未开放或已停门),结论::未开放或已停门);
    核(入口下键(测,根码)==键);
    // 首建核收保持串行。只有已核收库重开后才令原码交回与新写竞争。
    std::barrier 齐(2);
    auto 线程=std::async(std::launch::async,[&]{
        发布请求 求{多点(1)};
        齐.arrive_and_wait();
        return 测.量("at_accept",0,1,[&]{return 测.库.发布(求);});
    });
    齐.arrive_and_wait();
    核(测.量("reaccept",0,1,[&]{return 测.库.核收引导({库号,true,根码});}).结果状态==结论::已核收);
    auto 继=线程.get();
    if (继.结果状态!=结论::已发表) {
        核拒绝(继,结论::未开放或已停门);
        继=测.写(多点(1),"successor");
    }
    核(继.发表情况==确定性::已发表 && 码(继)>长列.back());
    逐码核(测,继);
    存回执(测.根/"entry-successor.ids",{码(继)});
    测.保存();
    测.关(true);
}

void Verification::IndexedValues() {
    实测 测("values",true);
    测.临时();
    const 直接值 标=std::string("K\0\xff",3);
    // 字段先于本片新键，同一个键既作自键也被两个普通宿主使用。
    auto 组=测.写({{{新字段{本片位置{2},本片位置{3},标}},
                    {新字段{本片位置{3},本片位置{3},标}},
                    {新节点{}},{新节点{{},0,true}},{新节点{}},{新节点{}},
                    {新字段{本片位置{4},本片位置{3},标}},
                    {新字段{本片位置{4},本片位置{5},标}},
                    {新字段{本片位置{2},本片位置{5},整(7)}},
                    {新字段{本片位置{2},本片位置{3},端点{本片位置{4}}}},
                    {新节点{{},0,true}},{新字段{本片位置{4},本片位置{10},标}}}},"declared");
    逐码核(测,组);
    auto 甲=码(组,2),键=码(组,3),乙=码(组,4),常=码(组,5),旁=码(组,10);
    auto 域=等值域(键,标);
    auto 附=域;
    附.附带键={常};
    auto 联=测.读({{域,等值域(键,标,false),附,{自键项{标}},等值域(旁,标),
                     等值域(常,标,false),字段(乙,键),{目标引用项{乙,键}}}},"sources");
    const auto& 列=联.逐项;
    for (unsigned i=0;i<3;++i) {
        核(列[i].size()==3);
        核等值(列[i][0],码(组,0),甲,键,标);
        核等值(列[i][1],码(组,1),键,键,标);
        核等值(列[i][2],码(组,6),乙,键,标);
    }
    核(列[2][0].附带.size()==1 && 列[2][0].附带[0].编码==码(组,8) && 列[2][1].附带.empty());
    核(列[2][2].附带.size()==1 && 列[2][2].附带[0].编码==码(组,7));
    for (unsigned i=3;i<8;++i) {
        constexpr std::array<unsigned,5> 位{1,11,7,6,9};
        核(列[i].size()==1 && 列[i][0].全项==组.映射[位[i-3]].后值);
    }
    测.读({{等值域(常,标)}},"not_enabled",0,结论::必要前提变化);
    测.读({{{逆查项{键,字段内容{乙},true}}}},"ordered_ref",0,结论::入口非法);
    测.读({{{逆查项{键,整数区间{0,1},true}}}},"ordered_range",0,结论::入口非法);
    auto 筛=域;
    筛.同宿主={{常,字段内容{整(7)}}};
    auto 条=测.读({{筛},窗口{8,1024,16*兆,8,兆}},"filtered",0,结论::批已到末端);
    核(条.批 && 条.批->已查==3 && 条.批->已交==1 && 条.逐项[0][0].编码==码(组));
    核(条.逐项[0][0].条件项.size()==1 && 条.逐项[0][0].条件项[0].编码==码(组,8));

    using 有符号=std::vector<std::int64_t>;
    using 无符号=std::vector<std::uint64_t>;
    const std::vector<直接值> 材料{
        整(INT64_MIN),整(0),整(INT64_MAX),有符号{},无符号{},std::string{},
        有符号{1,1,2},有符号{1,2,1},无符号{1,1,2},无符号{1,2,1},
        有符号{INT64_MIN,0,INT64_MAX,-1,0},有符号{INT64_MIN,0,INT64_MAX,-1,-1},
        无符号{0,UINT64_MAX,0,1,1},无符号{0,UINT64_MAX,0,1,UINT64_MAX},
        std::string("K\0\xfe",3),std::string("K\0\xff\0",4)};
    变化组 放;
    for (const auto& 值:材料) 放.项.push_back({新字段{甲,键,值}});
    auto 回=测.写(std::move(放),"branches");
    for (std::size_t i=0;i<材料.size();++i) 核单值(测,键,材料[i],码(回,i),甲);
    测.写(单项({改字段{码(回),材料.front()}}),"unchanged",0,结论::零变化);
    auto 变型=测.写(单项({改字段{码(回),直接值{无符号{0,1}}},true,true}),"retype");
    核(变型.映射[0].前值==回.映射[0].后值 && 码(变型)==码(回));
    核(测.查(等值域(键,材料.front())).empty());
    核单值(测,键,无符号{0,1},码(回),甲);

    // 同值跨叶，末项为该树的最大长键。仅变最后字节，保留原字段码。
    std::string 文(128,'x');
    文[65]='\0';
    const 直接值 共同=文;
    auto 等=等值域(键,共同);
    变化组 长组;
    for (unsigned i=0;i<512;++i) 长组.项.push_back({新字段{i%2 ? 甲 : 乙,键,共同}});
    auto 长回=测.写(std::move(长组),"duplicate_run");
    码列 表;
    for (auto& 项:长回.映射) 表.push_back(项.编码);
    核(std::is_sorted(表.begin(),表.end()) && std::adjacent_find(表.begin(),表.end())==表.end());
    auto 全核=[&]{
        auto 实=测.查(等,"all_equal",表.size());
        核(实.size()==表.size());
        for (std::size_t i=0;i<实.size();++i)
            核等值(实[i],表[i],i%2 ? 甲 : 乙,键,共同);
        测.判({计数项{等}},结论::已计数,表.size());
        测.判({相等项{等,表}},结论::核对成立);
    };
    全核();
    auto 较小=文;
    较小.back()='a';
    窗口 相邻{1,65536,1024*兆,1,兆};
    相邻.下界=表[2];
    auto 邻=测.读({{等值域(键,较小)},相邻},"adjacent_absent",0,结论::批已到末端);
    核(邻.批 && 邻.批->到末端 && 邻.批->已查==0 && 邻.批->已交==0 && !邻.批->末键);
    核(邻.逐项.size()==1 && 邻.逐项.front().empty());
    窗口 批{37,65536,1024*兆,37,兆};
    批.下界=表[2];
    批.上界=表[509];
    std::size_t 次=2;
    while (次<509) {
        auto 回执=测.量("ordered_page",次,1,[&]{return 测.库.读取({{等},批});});
        核(回执.批 && 回执.批->末键 && 回执.逐项.size()==1);
        auto& 进=*回执.批;
        核(进.已查 && 进.已查<=37 && 进.已查==进.已交 && 进.已交==回执.逐项[0].size());
        for (auto& 项:回执.逐项[0]) {
            核(次<509);
            核等值(项,表[次],次%2 ? 甲 : 乙,键,共同);
            ++次;
        }
        核(进.到末端==(次==509) && 回执.结果状态==(进.到末端 ? 结论::批已到末端 : 结论::批已推进));
        if (!批.上次) {
            auto 改=批;
            改.上次=进.末键;
            测.读({{等值域(键,共同,false)},改},"cursor_policy",0,结论::入口非法);
            测.读({{等值域(键,标)},改},"cursor_value",0,结论::入口非法);
        }
        批.上次=进.末键;
    }
    核读限额(测,等,窗口{8,1024,16*兆,8,1},"short_output");
    auto 原尾=表.back(); 表.pop_back();
    文.back()='a';
    auto 改=测.写(单项({改字段{原尾,直接值{文}},true,true}),"separator");
    核(码(改)==原尾 && 改.映射[0].前值==长回.映射.back().后值);
    核单值(测,键,文,原尾,甲);
    全核();
    测.写({{{删除项{{种类::字段,原尾}}},{删除项{{种类::字段,表.back()}}}}},"remove_tail");
    表.pop_back();
    核(测.查(等值域(键,文)).empty());
    全核();
    测.写({{{删除项{{种类::字段,码(组,11)}}},{删除项{{种类::节点,旁}}}}},"retire_key");
    测.读({{等值域(旁,标)}},"removed_key",0,结论::对象未找到);
    测.证据<<"declared_after_field=1 exact_branches="<<材料.size()<<" duplicate=512 bounded=507 left="<<表.size()<<std::endl;
    测.关();
}

void Verification::IndexedRace() {
    实测 测("domainrace",true);
    测.临时();
    auto 点=测.写({{{新节点{{},0,true}},{新节点{}},{新节点{}},{新节点{}}}});
    auto 键=码(点),类键=码(点,1),型键=码(点,2),目标=码(点,3);
    auto 限定域=[&](直接值 值){
        auto 域=等值域(键,值);
        域.同宿主={{类键,字段内容{目标}},{型键,字段内容{整(1)}}};
        return 域;
    };
    unsigned 甲胜{};
    for (unsigned 轮=0;轮<64;++轮) {
        auto 类型=轮%4;
        auto 左值=整(2*轮),右值=类型==3 ? 整(2*轮+1) : 左值;
        auto 左域=限定域(左值),右域=限定域(右值);
        auto 初=测.写({{{新节点{}},{新节点{}},
                        {新字段{本片位置{0},类键,端点{目标}}},
                        {新字段{本片位置{1},类键,端点{目标}}},
                        {新字段{本片位置{0},型键,整(类型==2 ? 0 : 1)}},
                        {新字段{本片位置{1},型键,整(1)}}}},"qualifiers",轮);
        auto 左主=码(初),右主=码(初,1);
        auto 左=单项({新字段{左主,键,左值}});
        auto 右=单项({新字段{右主,键,右值}});
        稳定码 原码;
        if (类型==1 || 类型==2) {
            auto 旧=测.写(单项({新字段{左主,键,类型==1 ? 整(-1) : 左值}}),"before_move",轮);
            原码=码(旧);
            if (类型==1) 左=单项({改字段{原码,左值},true,true});
            else 左=单项({改字段{码(初,4),整(1)},true,true});
        }
        auto 先=测.读({{左域,右域}},"vacant",轮);
        核(先.逐项[0].empty() && 先.逐项[1].empty());
        左.前提.push_back(空且唯一(左域));
        右.前提.push_back(空且唯一(右域));
        if (!类型) {
            auto 双=左;
            双.项.push_back(右.项.front());
            核拒绝(测.写(std::move(双),"two_at_once",轮,结论::重复或基数冲突),结论::重复或基数冲突);
            核(测.查(左域,"after_pair_reject",轮).empty());
        }
        std::barrier 齐(2);
        auto 发=[&](bool 前){
            发布请求 求{前 ? std::move(左) : std::move(右)};
            齐.arrive_and_wait();
            return 测.量(前 ? "claim_a" : "claim_b",轮,1,[&]{return 测.库.发布(求);});
        };
        const bool 先左=轮%8<4;
        auto 线=std::async(std::launch::async,发,先左);
        auto 本=发(!先左),他=线.get();
        const auto& 甲=先左 ? 他 : 本;
        const auto& 乙=先左 ? 本 : 他;
        bool 成甲=甲.结果状态==结论::已发表;
        bool 成乙=乙.结果状态==结论::已发表;
        核(类型==3 ? 成甲 && 成乙 : 成甲!=成乙);
        if (成甲) {
            ++甲胜;
            核(甲.发表情况==确定性::已发表 && 甲.映射.size()==1);
            if (类型==1) 核(码(甲)==原码);
            if (类型==2) 核(码(甲)==码(初,4));
        } else 核拒绝(甲,结论::必要前提变化);
        if (成乙) 核(乙.发表情况==确定性::已发表 && 乙.映射.size()==1);
        else 核拒绝(乙,结论::必要前提变化);

        auto 后=测.读({{左域,右域,字段(左主,键),字段(右主,键),字段(左主,型键)}},"claims",轮);
        auto& 项=后.逐项;
        核(项[0].size()==1 && 项[1].size()==1 && 项[4].size()==1);
        核等值(项[0][0],成甲 ? (类型==2 ? 原码 : 码(甲)) : 码(乙),成甲 ? 左主 : 右主,键,左值);
        核等值(项[1][0],成乙 ? 码(乙) : 项[0][0].编码,成乙 ? 右主 : 左主,键,右值);
        核(项[0][0].条件项.size()==2 && 项[1][0].条件项.size()==2);
        核(项[2].size()==((成甲 || 类型==1 || 类型==2) ? 1u : 0u) && 项[3].size()==(成乙 ? 1u : 0u));
        if (成甲) 核(项[2][0].全项==项[0][0].全项);
        if (成乙) 核(项[3][0].全项==项[1][0].全项);
        if (!成甲 && (类型==1 || 类型==2))
            核(项[2][0].全项==记录{字段关系{原码,左主,键,类型==1 ? 整(-1) : 左值}});
        核(项[4][0].全项==记录{字段关系{码(初,4),左主,型键,整(类型==2 && !成甲 ? 0 : 1)}});
    }
    测.证据<<"rounds=64 same=16 moved=16 predicate_only=16 independent=16 accepted_a="<<甲胜<<std::endl;
    测.关();
}

namespace {
// 每次调用只记录调用方实际可见的数据。准备和就绪时刻在计时边界之前，输出在调用返回后。
struct 等值负载 {
    实测& 测;
    稳定码 主,键;
    unsigned 总;
    void 读取(const char* 名,负载 档,const 直接值& 值,const 码列& 应有,bool 分批=false) const {
        档.准备=当前();
        档.目标=static_cast<int>(应有.size());
        读取请求 求{{等值域(键,值)}};
        if (分批) 求.分批=窗口{2048,65536,1024*兆,2048,4*兆};
        档.备妥=当前();
        auto 回=测.量(名,总,1,[&]{return 测.库.读取(求);},0,档);
        核(回.结果状态==(分批 ? 结论::批已到末端 : 结论::完整已读));
        核(回.逐项.size()==1 && 回.逐项[0].size()==应有.size() && 回.批.has_value()==分批);
        if (分批) {
            const auto& 批=*回.批;
            核(批.到末端 && 批.已查==应有.size() && 批.已交==应有.size());
            核(批.页数>0 && 批.读字节==批.页数*16384 && 批.交付字节<=求.分批->返回字节);
            核(批.末键.has_value()==!应有.empty());
            if (!应有.empty()) 核(批.交付字节 && 批.末键->最后完成键.size()==1 && 批.末键->最后完成键.front()==应有.back());
        }
        for (std::size_t i=0;i<应有.size();++i) 核等值(回.逐项[0][i],应有[i],主,键,值);
    }
    void 数量(负载 档,const 直接值& 值,unsigned 数) const {
        档.准备=当前();
        档.目标=static_cast<int>(数);
        核对请求 求{计数项{等值域(键,值)}};
        档.备妥=当前();
        auto 回=测.量("hot_count",总,1,[&]{return 测.库.核对(求);},0,档);
        核(回.结果状态==结论::已计数);
        核(数 ? 回.数量高字在前==std::vector<std::uint64_t>{数} : 回.数量高字在前.empty());
    }
    发布请求 申请(const 直接值& 值) const {
        auto 组=单项({新字段{主,键,值}});
        组.前提.push_back(空且唯一(等值域(键,值)));
        return 发布请求{std::move(组)};
    }
    发布结果 写(const char* 名,负载 档,const 发布请求& 求) const {
        档.备妥=当前();
        auto 回=测.量(名,总,1,[&]{return 测.库.发布(求);},0,档);
        核(回.结果状态==结论::已发表 && 回.发表情况==确定性::已发表 && 回.映射.size()==1);
        return 回;
    }
    void 混合(负载 档,const 直接值& 读值,const 码列& 应有) const {
        // 每个写者使用不同保留值。清理完自己的新项再进入下一轮。
        const auto 前值=整(-10000-2*static_cast<std::int64_t>(档.序));
        const auto 后值=整(-10001-2*static_cast<std::int64_t>(档.序));
        读取("mix_read",档,读值,应有);
        读取("mix_absent",档,前值,{});
        档.目标=0;
        档.准备=当前();
        auto 新=写("mix_unique",档,申请(前值));
        码列 号{码(新)};
        读取("mix_added",档,前值,号);
        档.目标=1;
        档.准备=当前();
        auto 改=写("mix_replace",档,发布请求{单项({改字段{号.front(),后值},true,true})});
        核(码(改)==号.front() && 改.映射.front().前值==新.映射.front().后值);
        读取("mix_left",档,前值,{});
        读取("mix_moved",档,后值,号);
        档.准备=当前();
        auto 删=写("mix_delete",档,发布请求{单项({删除项{{种类::字段,号.front()}},true,false})});
        核(码(删)==号.front() && 删.映射.front().前值==改.映射.front().后值);
        读取("mix_removed",档,后值,{});
    }
};

// 同一起点。构造或校验失败也撤下本参与方，避免其它测试线程永久滞留。
template<class 工作> void 并发办理(unsigned 路数,工作 办) {
    std::barrier 同步(路数);
    std::atomic_bool 中断{};
    auto 集合=[&]{
        同步.arrive_and_wait();
        核(!中断.load());
    };
    auto 单路=[&](unsigned 路){
        try {
            集合();
            办(路,集合);
        } catch (...) {
            中断=true;
            同步.arrive_and_drop();
            throw;
        }
    };
    std::vector<std::future<void>> 线程;
    线程.reserve(路数);
    try {
        for (unsigned 路=0;路<路数;++路) 线程.push_back(std::async(std::launch::async,单路,路));
    } catch (...) {
        中断=true;
        for (auto i=线程.size();i<路数;++i) 同步.arrive_and_drop();
        throw;
    }
    for (auto& 线:线程) 线.get();
}

void 热点申请(const 等值负载& 负, unsigned 路数) {
    std::vector<发布结果> 回(路数);
    并发办理(路数,[&](unsigned 路,const auto& 同步){
        for (unsigned i=0;i<128;++i) {
            const auto 值=整(-30000-static_cast<std::int64_t>(i));
            负载 档{路数,i,0};
            负.读取("contest_empty",档,值,{});
            档.准备=当前();
            auto 求=负.申请(值);
            档.备妥=当前();
            同步();
            回[路]=负.测.量("contest",负.总,1,[&]{return 负.测.库.发布(求);},0,档);
            同步();
            if (!路) {
                码列 胜;
                for (auto& 答:回) {
                    if (答.结果状态==结论::已发表) {
                        核(答.发表情况==确定性::已发表 && 答.映射.size()==1);
                        胜.push_back(码(答));
                    } else 核拒绝(答,结论::必要前提变化);
                }
                核(胜.size()==1);
                负.读取("contest_winner",档,值,胜);
                档.准备=当前();
                档.目标=1;
                负.写("contest_reset",档,发布请求{单项({删除项{{种类::字段,胜.front()}}})});
                负.读取("contest_removed",档,值,{});
            }
            同步();
        }
    });
}
}

void Verification::IndexedCost() {
    实测 测("indexedcost",true);
    测.临时(1024*兆);
    auto 点=测.写({{{新节点{}},{新节点{{},0,true}},{新节点{{},0,true}}}},"keys");
    const auto 主=码(点),键=码(点,1),另=码(点,2);
    const std::array<直接值,3> 请求值{整(0),整(-1),整(-32)};
    std::array<码列,3> 命中表;
    std::string 前缀(96,'p');
    变化组 对照;
    对照.项.push_back({新字段{主,另,整(0)}});
    for (unsigned i=0;i<1024;++i) {
        auto 文=前缀;
        文[94]=static_cast<char>(i/256); 文[95]=static_cast<char>(i%256);
        对照.项.push_back({新字段{主,另,直接值{文}}});
    }
    auto 旁=测.写(std::move(对照),"prefixes");
    前缀[94]=2; 前缀[95]=0;
    码列 长号{码(旁,513)},旁号{码(旁)},重复;
    unsigned 已有{};
    for (auto 总:{1024u,10240u,102400u}) {
        while (已有<总) {
            变化组 组;
            for (unsigned i=已有;i<已有+1024;++i)
                组.项.push_back({新字段{主,键,整(i==0 ? -1 : i<=32 ? -32 : static_cast<int>(i))}});
            auto 新=测.写(std::move(组),"load_distinct",总);
            if (!已有) {
                命中表[1].push_back(码(新));
                for (unsigned i=1;i<=32;++i) 命中表[2].push_back(码(新,i));
            }
            已有+=1024;
        }
        等值负载 负{测,主,键,总},旁负{测,主,另,总};
        负.读取("first_absent",{1},请求值[0],命中表[0]);
        负.读取("first_window",{1},请求值[0],命中表[0],true);
        auto 重数=总==1024 ? 64u : 总==10240 ? 256u : 1024u;
        变化组 同;
        同.项.assign(重数-重复.size(),变化项{新字段{主,另,整(-32)}});
        auto 新=测.写(std::move(同),"load_equal",总);
        for (const auto& 项:新.映射) 重复.push_back(项.编码);
        测.资源("loaded");
        for (unsigned i=0;i<128;++i) {
            旁负.读取("other_key",{1,i},请求值[0],旁号);
            旁负.读取("long_prefix",{1,i},前缀,长号);
            旁负.读取("prefix_window",{1,i},前缀,长号,true);
            旁负.读取("equal_growth",{1,i},请求值[2],重复);
            旁负.读取("growth_window",{1,i},请求值[2],重复,true);
        }
        for (unsigned 路数:{1u,4u,8u}) {
            并发办理(路数,[&](unsigned 路,const auto& 同步){
                for (unsigned j=0;j<3;++j) {
                    负.读取("warm",{路数,路},请求值[j],命中表[j]);
                    负.读取("warm_window",{路数,路},请求值[j],命中表[j],true);
                }
                同步();
                for (unsigned i=路;i<128;i+=路数) for (unsigned j=0;j<3;++j) {
                    负.读取("hot",{路数,i},请求值[j],命中表[j]);
                    负.读取("hot_window",{路数,i},请求值[j],命中表[j],true);
                    负.数量({路数,i},请求值[j],static_cast<unsigned>(命中表[j].size()));
                }
                同步();
                for (unsigned i=路;i<128;i+=路数) 负.混合({路数,i},请求值[i%3],命中表[i%3]);
            });
            热点申请(负,路数);
            // 仅在各档结束后用普通结构范围独立查全，不将整键核对混入定位耗时。
            测.判({计数项{字段(主,键)}},结论::已计数,总);
            测.证据<<"size="<<总<<" workers="<<路数<<" hot_per_cell=128 mixed=128 contest_rounds=128"
                    <<" duplicate_control="<<重数<<std::endl;
        }
        测.资源("finished_size");
    }
    测.关();
}
}
