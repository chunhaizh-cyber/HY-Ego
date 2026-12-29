#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "概念.验证.h"
#include "../领域/结构.概念.h"
#include <filesystem>
#include <stdexcept>
#include <string_view>

namespace DataL2 {
namespace {
using namespace 海中鱼巣;
using namespace 海中鱼巣::基础数据;
using 类 = 重构_本体类别;
using 码 = 重构_概念结论;
using 源 = 重构_治理类型来源;
constexpr 库标识 库号{0x91,0xaf,0xff,0xa8,0x18,0x43,0x43,0x73,0xbb,0x15,0xc1,0xef,0xe4,0x2e,0x19,0x07};

void 检查(bool 真, int 行) {
    if (!真) throw std::runtime_error("DataL2 concepts line " + std::to_string(行));
}
#define 核(...) 检查((__VA_ARGS__), __LINE__)

std::string 本轮(bool 首建) {
    wchar_t 标识[40]{};
    核(GetEnvironmentVariableW(L"HY_L2_RUN", 标识, 40) == 32
        && std::wstring_view(标识).find_first_not_of(L"0123456789abcdef") == std::wstring_view::npos);
    std::filesystem::path 根 = LR"(D:\TEMP\海中鱼巣\DATA-L2-01)";
    根 /= 标识;
    for (auto 路 = 根; 路 != 路.root_path(); 路 = 路.parent_path()) {
        auto 属性 = GetFileAttributesW(路.c_str());
        核(属性 != INVALID_FILE_ATTRIBUTES && (属性 & FILE_ATTRIBUTE_DIRECTORY)
            && !(属性 & FILE_ATTRIBUTE_REPARSE_POINT));
    }
    根 /= "concepts";
    if (首建) 核(!std::filesystem::exists(根));
    else {
        auto 属性 = GetFileAttributesW(根.c_str());
        核(属性 != INVALID_FILE_ATTRIBUTES && !(属性 & FILE_ATTRIBUTE_REPARSE_POINT));
    }
    auto 文 = 根.u8string();
    return {文.begin(), 文.end()};
}

std::vector<命中> 读(新_基础数据集& 库, 驱动项 范围) {
    读取请求 求;
    求.项.push_back(读取项{std::move(范围)});
    auto 回 = 库.读取(求);
    核(回.结果状态 == 结论::完整已读 && 回.逐项.size() == 1);
    return std::move(回.逐项.front());
}

void 验证(bool 首建) {
    新_基础数据集 库;
    重构_四根引用 引用;
    重构_概念类 服务(库, 引用);
    重构_特征值类 值(库);
    auto& 类型 = 服务.特征概念();
    核(!引用.获取() && 服务.读取四根().状态 == 码::未初始化);
    核(类型.读取先天类型(源::安全值).状态 == 码::未初始化);
    auto 开 = 库.打开({本轮(首建), 首建 ? 意图::首建 : 意图::重开, 库号});
    核(开.结果状态 == 结论::已打开 && 开.已核收 != 首建 && 开.入口根.has_value() != 首建);
    const auto 方式 = 首建 ? 重构_引导方式::受控首建 : 重构_引导方式::原库重开;
    if (首建) {
        auto 缺 = 服务.初始化(方式);
        核(缺.状态 == 码::材料缺失 && !缺.根组 && !缺.发表 && !引用.获取());
    }
    核(值.初始化(方式).状态 == 重构_特征值结论::就绪);
    if (首建) {
        auto 缺 = 服务.初始化(重构_引导方式::原库重开);
        核(缺.状态 == 码::材料缺失 && !缺.发表 && !引用.获取());
    }
    auto 初 = 服务.初始化(方式);
    核(初.状态 == 码::就绪 && 初.根组 && 初.发表.has_value() == 首建);
    auto 再 = 服务.初始化(方式);
    auto 取 = 服务.读取四根();
    核(再.根组 && !再.发表 && 取.根组 && 取.状态 == 码::已读取 && 引用.获取());
    std::array<稳定码, 6> 码组{};
    for (std::size_t i = 0; i < 4; ++i) {
        const auto& 根 = 初.根组->at(i);
        auto 单 = 服务.读取本体根(static_cast<类>(i));
        auto 定 = 服务.核验本体根(根.身份);
        核(单.根 && 定.根 && 单.根->身份 == 根.身份 && 定.根->类别 == 根.类别);
        核(根.直接上位.empty() && 再.根组->at(i).身份 == 根.身份
            && 取.根组->at(i).身份 == 根.身份 && 引用.获取()->at(i).身份 == 根.身份);
        码组[i] = 根.身份.编码;
        核(读(库, 邻接项{码组[i], 方向::入向, 边类::父子}).empty());
    }
    核(服务.读取本体根(static_cast<类>(-1)).状态 == 码::输入非法);
    核(服务.核验本体根({}).状态 == 码::输入非法);
    if (首建) 核(类型.初始化(重构_引导方式::原库重开).状态 == 码::材料缺失);
    auto 键 = 类型.初始化(方式);
    核(键.状态 == 码::就绪 && 键.发表.has_value() == 首建);
    核(类型.获取先天类型({码组[3]}).状态 == 码::非本类);
    核(类型.建立或取得先天类型(static_cast<源>(-1)).状态 == 码::输入非法);
    for (std::size_t i = 0; i < 2; ++i) {
        auto 来源 = static_cast<源>(i);
        if (首建) {
            auto 无 = 类型.读取先天类型(来源);
            核(无.状态 == 码::未找到 && !无.信息 && !无.发表);
        }
        auto 建 = 类型.建立或取得先天类型(来源);
        核(建.状态 == (首建 ? 码::已建立 : 码::已复用) && 建.信息 && 建.发表.has_value() == 首建);
        auto 复用 = 类型.建立或取得先天类型(来源);
        核(复用.状态 == 码::已复用 && !复用.发表 && 复用.信息 && 复用.信息->身份 == 建.信息->身份);
        auto 单 = 类型.获取先天类型(建.信息->身份);
        核(单.状态 == 码::已读取 && 单.信息);
        const auto& 义 = *单.信息;
        核(义.身份 == 建.信息->身份 && 义.直接上位.编码 == 码组[1] && 义.来源 == 来源);
        核(义.下界 == (i ? INT64_MIN : 0) && 义.上界 == INT64_MAX && !义.单位 && !义.引用实例数);
        核(义.材料 == 重构_特征材料::I64标量 && 义.比较 == 重构_特征比较::I64数值
            && 义.聚合 == 重构_特征聚合::I64连续值归组 && 义.生命周期 == 重构_概念生命周期::活跃);
        核(服务.核验本体根(义.身份).状态 == 码::非本类);
        码组[i+4] = 义.身份.编码;
    }
    for (std::size_t i = 0; i < 码组.size(); ++i) {
        核(码组[i] != 稳定码{});
        for (std::size_t j = 0; j < i; ++j) 核(码组[j] != 码组[i]);
    }
    // 中性入口保留实际发布的引用，跨进程不序列化或截断稳定码。
    稳定码 锚;
    if (首建) {
        变化组 组;
        组.项.push_back(变化项{新节点{}});
        for (const auto& 编码 : 码组)
            组.项.push_back(变化项{新字段{本片位置{0}, 本片位置{0}, 端点{编码}}});
        auto 回 = 库.发布({std::move(组)});
        核(回.结果状态 == 结论::已发表 && 回.映射.size() == 7);
        锚 = 回.映射.front().编码;
    } else 锚 = *开.入口根;
    auto 引 = 读(库, 宿主字段项{锚, 锚});
    核(引.size() == 码组.size());
    for (std::size_t i = 0; i < 引.size(); ++i)
        核(引[i].全项 && std::get<字段关系>(*引[i].全项).内容 == 字段内容{码组[i]});
    核(库.核收引导({库号, true, 锚}).结果状态 == 结论::已核收);
    核(库.保存屏障({120000}).结果状态 == 结论::保存已确认);
    auto 关 = 库.关闭({});
    核(关.结果状态 == 结论::已关闭 && 关.末次保存 == 保存结论::已确认
        && 关.检查点核收 == 保存结论::已确认);
    核(服务.读取四根().状态 == 码::已停门 && 类型.读取先天类型(源::服务值).状态 == 码::已停门);
}
} // namespace
void Concepts::Roots() { 验证(true); }
void Concepts::Restored() { 验证(false); }
} // namespace DataL2
