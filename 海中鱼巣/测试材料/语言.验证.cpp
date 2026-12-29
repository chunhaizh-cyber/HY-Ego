#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "语言.验证.h"
#include "../领域/结构.语言.h"
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string_view>

namespace DataL2 {
namespace {
using namespace 海中鱼巣;
using namespace 海中鱼巣::基础数据;
using 判 = 重构_结构结论;
using 款 = 重构_条款;
constexpr 库标识 库号{0x3b,0x85,0xff,0xa8,0x18,0x43,0x43,0x73,0xbb,0x15,0xc1,0xef,0xe4,0x2e,0x19,0x07};

void 检查(bool 真, int 行) {
    if (!真) throw std::runtime_error("DataL2 languages line " + std::to_string(行));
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
    根 /= "languages";
    if (首建) 核(!std::filesystem::exists(根));
    else {
        auto 属性 = GetFileAttributesW(根.c_str());
        核(属性 != INVALID_FILE_ATTRIBUTES && !(属性 & FILE_ATTRIBUTE_REPARSE_POINT));
    }
    auto 文 = 根.u8string();
    return {文.begin(), 文.end()};
}

std::string 取文(const wchar_t* 相对名) {
    wchar_t 路径[1024]{};
    auto 数 = GetEnvironmentVariableW(L"HY_L2_SOURCE", 路径, 1024);
    核(数 && 数 < 1024);
    std::ifstream 流(std::filesystem::path(路径) / 相对名, std::ios::binary);
    核(流.is_open());
    std::string 文{std::istreambuf_iterator<char>(流), std::istreambuf_iterator<char>()};
    核(!流.bad() && !文.empty());
    return 文;
}

std::string 取行(const std::string& 文, std::int64_t 行) {
    std::size_t 起 = 0;
    for (std::int64_t i = 1; i < 行; ++i) {
        auto 末 = 文.find('\n', 起);
        核(末 != std::string::npos);
        起 = 末+1;
    }
    return 文.substr(起, 文.find_first_of("\r\n", 起)-起);
}

void 验证(bool 首建) {
    新_基础数据集 库;
    重构_特征值类 值(库);
    重构_不可变材料类 材料(库);
    重构_语言类 语言(库, 材料);
    const auto 方式 = 首建 ? 重构_引导方式::受控首建 : 重构_引导方式::原库重开;
    auto 开 = 库.打开({本轮(首建), 首建 ? 意图::首建 : 意图::重开, 库号});
    核(开.结果状态 == 结论::已打开 && 开.已核收 != 首建);
    核(语言.初始化(方式).状态 == 判::未初始化);
    核(值.初始化(方式).状态 == 重构_特征值结论::就绪);
    auto 材初 = 材料.初始化(方式);
    核(材初.状态 == 判::就绪 && 材初.发表.has_value() == 首建);
    auto 语初 = 语言.初始化(方式);
    核(语初.状态 == 判::就绪 && 语初.发表.has_value() == 首建);
    核(语言.建立或取得语言("zh").状态 == 判::输入非法);
    核(语言.按登记键查询("EN").状态 == 判::输入非法);
    核(材料.获取材料({}).状态 == 判::输入非法);
    核(语言.获取语言({}).状态 == 判::输入非法);
    if (首建) {
        核(材料.读取规范化合同().状态 == 判::材料缺失);
        auto 缺 = 语言.建立或取得语言("zh-CN");
        核(缺.状态 == 判::材料缺失 && !缺.发表 && !缺.信息);
        核(语言.按登记键查询("zh-CN").状态 == 判::未找到);
        const std::array 文档{
            取文(LR"(规范/详细设计/20261114_DICT-QUERY-MATERIAL_词典材料取得与词条隔离求值详细设计_v0.1.md)"),
            取文(LR"(规范/详细设计/20261113_DICT-TRUSTED-LEARNING_可信词典到词条与概念学习路线及来源包详细设计_v0.1.md)"),
            取文(LR"(规范/4240_子规范_语言词条与概念空间纯结构统一合同.md)")
        };
        auto 错 = 材料.登记原文(款::字节精确, 文档[0]);
        核(错.状态 == 判::输入非法 && !错.信息 && !错.发表);
        核(材料.读取原文(款::字节精确).状态 == 判::未找到);
        constexpr std::array<std::int64_t,3> 行{1068,1550,68};
        for (std::size_t i = 0; i < 文档.size(); ++i) {
            auto 条 = static_cast<款>(i);
            auto 写 = 材料.登记原文(条, 文档[i]);
            核(写.状态 == 判::新建 && 写.发表 && 写.信息);
            auto 原 = 取行(文档[i], 行[i]);
            核(写.信息->原文 == 原 && 写.信息->来源.行 == 行[i] && 写.信息->身份.编码 != 写.信息->来源.节点);
            auto 再 = 材料.登记原文(条, 文档[i]);
            核(再.状态 == 判::复用 && !再.发表 && 再.信息 && 再.信息->身份.编码 == 写.信息->身份.编码);
            核(再.信息->来源.节点 == 写.信息->来源.节点 && 再.信息->原文 == 原);
        }
    }
    auto 合 = 材料.读取规范化合同();
    核(合.状态 == 判::已读 && 合.信息);
    const auto& 据 = 合.信息->登记出处;
    核(合.信息->字节精确.原文.find("严格UTF8字节精确规范化合同") != std::string::npos);
    核(合.信息->词面限制.原文.find("U+FFFD") != std::string::npos);
    for (const auto* 项 : {&据, static_cast<const 重构_条文*>(&合.信息->字节精确), static_cast<const 重构_条文*>(&合.信息->词面限制)}) {
        auto 读 = 材料.获取材料(项->身份);
        核(读.信息 && 读.信息->来源.节点 == 项->来源.节点 && 读.信息->原文 == 项->原文);
        核(读.信息->字节数 == static_cast<std::int64_t>(项->原文.size()) && 读.信息->摘要.size() == 64);
        核(读.信息->格式 == 据.格式 && 读.信息->创建UTC纳秒 > 0);
    }
    核(语言.获取语言({据.身份.编码}).状态 == 判::非本类);
    稳定码 中文, 根;
    for (auto 名 : {"zh-CN", "en"}) {
        auto 新 = 首建 ? 语言.建立或取得语言(名) : 语言.按登记键查询(名);
        核(新.状态 == (首建 ? 判::新建 : 判::已读) && 新.发表.has_value() == 首建 && 新.信息);
        auto 码 = 新.信息->身份;
        auto 再 = 语言.建立或取得语言(名);
        核(再.状态 == 判::复用 && !再.发表 && 再.信息 && 再.信息->身份.编码 == 码.编码);
        auto 读 = 语言.获取语言(码);
        核(读.信息 && 读.信息->登记键 == 名 && 读.信息->登记出处.编码 == 据.身份.编码);
        核(读.信息->创建UTC纳秒 == 新.信息->创建UTC纳秒 && 读.信息->归属边 == 新.信息->归属边);
        核(材料.获取材料({码.编码}).状态 == 判::非本类);
        if (中文 == 稳定码{}) { 中文 = 码.编码; 根 = 读.信息->组织根; }
        else 核(码.编码 != 中文 && 根 == 读.信息->组织根);
    }
    核(首建 ? !开.入口根 : 开.入口根 == 根);
    核(库.核收引导({库号, true, 根}).结果状态 == 结论::已核收);
    核(库.保存屏障({120000}).结果状态 == 结论::保存已确认);
    auto 关 = 库.关闭({});
    核(关.结果状态 == 结论::已关闭 && 关.末次保存 == 保存结论::已确认 && 关.检查点核收 == 保存结论::已确认);
    核(材料.读取规范化合同().状态 == 判::停门 && 语言.获取语言({中文}).状态 == 判::停门);
}
} // namespace
void Languages::RegisterEvidence() { 验证(true); }
void Languages::RecoverEvidence() { 验证(false); }
} // namespace DataL2
