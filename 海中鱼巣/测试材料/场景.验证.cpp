#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "场景.验证.h"
#include "../领域/结构.概念.h"
#include "../领域/结构.场景.h"
#include <filesystem>
#include <stdexcept>
#include <string_view>

namespace DataL2 {
namespace {
using namespace 海中鱼巣;
using namespace 海中鱼巣::基础数据;
using 判 = 重构_结构结论;
using 码 = 重构_概念结论;
using 源 = 重构_治理类型来源;
constexpr 库标识 库号{0x79,0x44,0xff,0xa8,0x18,0x43,0x43,0x73,0xbb,0x15,0xc1,0xef,0xe4,0x2e,0x19,0x07};

void 检查(bool 真, int 行) {
    if (!真) throw std::runtime_error("DataL2 worlds line " + std::to_string(行));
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
    根 /= "worlds";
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
    重构_概念类 概念(库, 引用);
    重构_特征值类 值(库);
    重构_存在类 存在(库, 概念.存在引用());
    重构_场景类 场景(库, 存在);
    const auto 方式 = 首建 ? 重构_引导方式::受控首建 : 重构_引导方式::原库重开;
    auto 开 = 库.打开({本轮(首建), 首建 ? 意图::首建 : 意图::重开, 库号});
    核(开.结果状态 == 结论::已打开 && 开.已核收 != 首建);
    核(!场景.全局根引用() && 场景.系统引导(方式).状态 == 判::未初始化);
    核(值.初始化(方式).状态 == 重构_特征值结论::就绪);
    auto 本体 = 概念.初始化(方式);
    核(本体.根组 && 概念.特征概念().初始化(方式).状态 == 码::就绪);
    for (auto 角色 : {源::安全值, 源::服务值})
        核(概念.特征概念().建立或取得先天类型(角色).信息.has_value());
    核(概念.初始化存在引用(方式).状态 == 判::就绪);
    核(存在.初始化(方式).状态 == 判::就绪);
    if (首建) {
        auto 缺 = 场景.系统引导(重构_引导方式::原库重开);
        核(缺.状态 == 判::材料缺失 && !缺.发表 && !缺.登记 && !场景.全局根引用());
    }
    auto 初 = 场景.系统引导(方式);
    核(初.状态 == 判::就绪 && 初.全局根 && 初.登记);
    for (const auto& 单 : 初.首三世界)
        核(单.状态 == (首建 ? 判::新建 : 判::已读) && 单.发表.has_value() == 首建);
    auto 根 = 初.全局根->编码;
    核(场景.全局根引用() && 场景.全局根引用()->编码 == 根);
    核(首建 ? !开.入口根 : 开.入口根 == 根);
    核(场景.读取世界根({根}).状态 == 判::非本类);
    核(场景.按需引导({根}).状态 == 判::输入非法);
    auto 再 = 场景.系统引导(方式);
    核(再.状态 == 判::就绪 && 再.全局根 && 再.全局根->编码 == 根 && !再.发表);
    for (const auto& 单 : 再.首三世界) 核(!单.发表);
    const auto& 表 = *初.登记;
    核(场景.查询世界根(表.外设).状态 == 判::未找到);
    if (首建) 核(读(库, 邻接项{根, 方向::出向, 边类::父子}).size() == 3);
    for (auto 类型 : {表.模拟, 表.抽象}) {
        if (首建) {
            核(场景.查询世界根(类型).状态 == 判::未找到);
            auto 加 = 场景.按需引导(类型);
            核(加.状态 == 判::新建 && 加.信息 && 加.发表);
            auto 复用 = 场景.按需引导(类型);
            核(复用.状态 == 判::复用 && 复用.信息 && !复用.发表 && 复用.信息->场景.编码 == 加.信息->场景.编码);
        }
    }
    std::vector<稳定码> 已见;
    for (auto 类型 : {表.现实, 表.自然语言, 表.内部治理, 表.模拟, 表.抽象}) {
        auto 查 = 场景.查询世界根(类型);
        核(查.信息 && 查.状态 == 判::已读 && 查.信息->类型 == 类型);
        auto& 项 = *查.信息;
        核(项.全局根.编码 == 根 && 项.场景.编码 == 项.身份.存在.编码 && 项.场景.编码 != 根);
        核(项.身份.存在根 == 本体.根组->at(0).身份.编码);
        auto 身份 = 存在.核零特征身份(项.身份.存在);
        核(身份.信息 && 身份.信息->存在根 == 项.身份.存在根);
        auto 定 = 场景.读取世界根(项.场景);
        核(定.信息 && 定.信息->类型 == 类型 && 定.信息->挂接 == 项.挂接);
        for (const auto& 已有 : 已见) 核(已有 != 项.场景.编码);
        已见.push_back(项.场景.编码);
    }
    核(读(库, 邻接项{根, 方向::出向, 边类::父子, 9102}).size() == 5);
    核(库.核收引导({库号, true, 根}).结果状态 == 结论::已核收);
    核(库.保存屏障({120000}).结果状态 == 结论::保存已确认);
    auto 关 = 库.关闭({});
    核(关.结果状态 == 结论::已关闭 && 关.末次保存 == 保存结论::已确认
        && 关.检查点核收 == 保存结论::已确认);
    核(场景.查询世界根(表.自然语言).状态 == 判::停门);
}
} // namespace
void Scenes::Worlds() { 验证(true); }
void Scenes::Rebind() { 验证(false); }
} // namespace DataL2
