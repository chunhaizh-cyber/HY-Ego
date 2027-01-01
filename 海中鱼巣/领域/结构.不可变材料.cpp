#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <bcrypt.h>
#include <chrono>
#include <limits>
#include "结构.不可变材料.h"

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
using namespace 条文内部;
using 款 = 重构_条款;
namespace {
constexpr std::array<const char*, 14> 标记{类型标记,
    "HY-Ego/4240/材料组织根/v1",
    "HY-Ego/4240/不可变材料类型/v1",
    "HY-Ego/4240/条文来源类型/v1",
    "HY-Ego/4240/UTF8条文格式/v1",
    "HY-Ego/4240/格式字段/v1",
    "HY-Ego/4240/字节数字段/v1",
    "HY-Ego/4240/SHA256字段/v1",
    "HY-Ego/4240/原文字段/v1",
    "HY-Ego/4240/创建UTC纳秒字段/v1",
    "HY-Ego/4240/来源文档字段/v1",
    "HY-Ego/4240/来源条款字段/v1",
    "HY-Ego/4240/来源版本字段/v1",
    "HY-Ego/4240/来源行字段/v1"
};
struct 依据 {
    const char *文档, *条款, *版本;
    std::int64_t 行, 长;
    const char *整文摘要, *摘要;
    std::size_t 行内起字节{};
};
constexpr 依据 批准[]{
    {"DICT-QUERY-MATERIAL", "8", "b15574f9510b12784bb45fd9cd783f1f76c10f2a", 1068, 299,
        "EC7DF76FBAC87DE2E547F59B625710DA6A47F9FF7C339F758D32A4A6D0843299",
        "5573B784078E2DC1BBF5411ABF68C7E0B1578D5971AB48E75137BC20EC6D8F0D"},
    {"DICT-TRUSTED-LEARNING", "10.80.1", "ac9f425364ed2c776e71660a5ac47f683e46697d", 1550, 522,
        "B5C7A1DFB89A742319FEC412482CDFE51153B2749E3520833362589102F2946A",
        "59A3303FED1925ADDE69854A4F4555032B883A6A3D5872F169DAA53FC8605FE6"},
    {"4240", "3", "9f02b4429448b8e24802c41dc83905d685b53df3", 68, 266,
        "7BBD3607E9325BF907324EEC52070E98C2D2A8A3B3611EF249E1F5AF87FFD436",
        "17C5B0287D7A115A70E573B8E57298F8D8FEB9028AD34BB4BC93FBB8213572A6"},
    {"最小结构定义种子", "LF:638-653/334-339", "59e0691015f745d925794248572abfdc03a42a31", 14, 15,
        "4FA81025B6E882919A79A6AD1A738A9399799B129BECDFEE73AEC608639E8F37",
        "00875BE8851F36D1FB7A1BF9856660C9DD63DB8E2E47983195F0BCC8B25036AE",17},
    {"最小结构定义种子", "LF:671-677/349-351", "59e0691015f745d925794248572abfdc03a42a31", 15, 6,
        "4FA81025B6E882919A79A6AD1A738A9399799B129BECDFEE73AEC608639E8F37",
        "070A8016FCC3DFFBEFD26E4D0C26CF5B7F46590AE9F1B65F0E2636581D05FFEF",17},
    {"学习资料_00_加法", "原始UTF-8/逐标量对齐/全文LF", "ef9cb56deebf720f09d8bc9a27bf5d12d7f75111", 1, 1296,
        "D1E27053B9DBD5D9384A1DE386640370B1F8CFB6675D30C4081B6E6471AF29B0",
        "D1E27053B9DBD5D9384A1DE386640370B1F8CFB6675D30C4081B6E6471AF29B0"},
    {"最小结构定义种子", "LF:621-630/325-330", "59e0691015f745d925794248572abfdc03a42a31", 14, 9,
        "4FA81025B6E882919A79A6AD1A738A9399799B129BECDFEE73AEC608639E8F37",
        "CC1834765430CFB5ECD65176DE4465D1B9C35165891F86FD4E3EC7D33928EA8B"},
    {"7150", "LF:3082-3094/1256-1260", "1ece396c01c82864bf4dbd1ead850a0a028a4a48", 46, 12,
        "74B3C52A309C0B906593A3721641972F6868E1036D2E8F4EC32A27080DFEDAD2",
        "56E9C6029BFFCEB2CC1A475A0182A9C200609990D17677265D874B8CCC6F61E4", 20},
    {"6120", "LF:20686-20695/7806-7809", "8ff2ea1de923511455b86c48bcad2246f7a95fcd", 187, 9,
        "FC20FF64D209E10F7E82EC1632912A260018FDDB37A0E4C2B58DAC07A5028406",
        "EFCBC81FD523818DCDD0C5F7C7C14278CDA0E660C96A95722A2F1D188AA270D8", 9},
    {"6120", "LF:21643-21655/8125-8129", "8ff2ea1de923511455b86c48bcad2246f7a95fcd", 187, 12,
        "FC20FF64D209E10F7E82EC1632912A260018FDDB37A0E4C2B58DAC07A5028406",
        "1178CE624B9F5D5338BD6A627230C8FA0AB09F59208CC079916D7ED2286558A2", 966},
    {"6120", "LF:20863-20878/7865-7870", "8ff2ea1de923511455b86c48bcad2246f7a95fcd", 187, 15,
        "FC20FF64D209E10F7E82EC1632912A260018FDDB37A0E4C2B58DAC07A5028406",
        "9A34475428239393DA75E6EA900B015A90BB36EFC7D8E3B3FAA0CD6DB3A43A86", 186}
};
static_assert(std::size(批准)==static_cast<std::size_t>(款::参与词面)+1);
constexpr std::int64_t 首项 = 9201, 来源角色 = 9204;
bool 有效款(款 项) noexcept { return 项 >= 款::语言登记 && 项 <= 款::参与词面; }
// 原材料位置不动，新增固定词面与语言组织角色分开。
constexpr std::int64_t 批准角色(款 项) noexcept {
    return 项<款::组成词面 ? 首项+static_cast<int>(项) :
        9780+static_cast<int>(项)-static_cast<int>(款::组成词面);
}
读取项 范围(const 稳定码& 根, 款 项) {
    return 读取项{邻接项{根, 方向::出向, 边类::父子, 批准角色(项)}};
}

bool 指纹(std::string_view 字节, const char* 期望, 答& 回, 判 不符) {
    if (字节.size() > std::numeric_limits<ULONG>::max()) { 回.状态 = 不符; return false; }
    unsigned char 输出[32]{};
    if (BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0,
        reinterpret_cast<PUCHAR>(const_cast<char*>(字节.data())), static_cast<ULONG>(字节.size()),
        输出, sizeof(输出)) < 0) { 回.状态 = 判::资源失败; return false; }
    constexpr char 表[] = "0123456789ABCDEF";
    for (auto 字 : 输出) {
        if (*期望++ != 表[字 >> 4] || *期望++ != 表[字 & 15]) { 回.状态 = 不符; return false; }
    }
    return true;
}

constexpr std::int64_t 接入基数 = 1LL << 60;
constexpr auto 固定 = "UTF-8/逐标量对齐/固定词面";
bool 词面合法(std::string_view 文) {
    return !文.empty() && !文.starts_with("\xEF\xBB\xBF") && 文.find("\xEF\xBF\xBD")==文.npos &&
        文.find('\0')==文.npos;
}
constexpr auto 对齐 = "UTF-8/逐标量对齐/整文";
std::int64_t 角色号(std::string_view 摘要) {
    if (摘要.size() != 64) return 0;
    std::int64_t 号 = 0;
    for (char 字 : 摘要.substr(0, 15)) {
        auto 位 = std::string_view("0123456789ABCDEF").find(字);
        if (位 == std::string_view::npos) return 0;
        号 = 号*16 + static_cast<std::int64_t>(位);
    }
    return 接入基数 + 号;
}
bool 合法文本(std::string_view 文) {
    return 文.empty() || (文.size() <= INT_MAX && MultiByteToWideChar(CP_UTF8,
        MB_ERR_INVALID_CHARS, 文.data(), static_cast<int>(文.size()), nullptr, 0) > 0);
}
bool 具名(std::string_view 名) {
    return !名.empty() && 名.find_first_not_of(" \r\n\t") != std::string_view::npos &&
        名.find_first_of("/\\") == std::string_view::npos && 名.find('\0') == std::string_view::npos && 合法文本(名);
}

bool 核文(std::string_view 文档, const 依据& 项, std::string& 原文, 答& 回) {
    if (文档.empty() || 文档.size() > std::numeric_limits<ULONG>::max()) { 回.状态 = 判::输入非法; return false; }
    if (项.行 == 1) {
        if (文档.size() != static_cast<std::size_t>(项.长)) { 回.状态 = 判::输入非法; return false; }
        if (!指纹(文档, 项.整文摘要, 回, 判::输入非法)) return false;
        原文.assign(文档);
        return true;
    }
    std::string 全;
    全.reserve(文档.size());
    for (std::size_t i = 0; i < 文档.size(); ++i) {
        if (文档[i] == '\r' && i+1 < 文档.size() && 文档[i+1] == '\n') continue;
        全.push_back(文档[i]);
    }
    if (!指纹(全, 项.整文摘要, 回, 判::输入非法)) return false;
    std::size_t 首 = 0;
    for (std::int64_t i = 1; i < 项.行; ++i) {
        auto 尾 = 全.find('\n', 首);
        if (尾 == std::string::npos) { 回.状态 = 判::内部不一致; return false; }
        首 = 尾+1;
    }
    auto 行长 = std::string_view(全).substr(首).find('\n');
    if (行长 == std::string_view::npos) 行长 = 全.size()-首;
    if (项.行内起字节 > 行长 || static_cast<std::size_t>(项.长) > 行长-项.行内起字节) {
        回.状态 = 判::内部不一致; return false;
    }
    原文 = 全.substr(首+项.行内起字节, static_cast<std::size_t>(项.长));
    if (原文.size() != static_cast<std::size_t>(项.长)) { 回.状态 = 判::内部不一致; return false; }
    return 指纹(原文, 项.摘要, 回, 判::内部不一致);
}
} // namespace

namespace 条文内部 {
std::int64_t 创建时间() noexcept {
    using namespace std::chrono;
    return duration_cast<nanoseconds>(system_clock::now().time_since_epoch()).count();
}

const 外部关系* 取边(const std::vector<命中>& 组, 答& 回) {
    if (组.size() != 1) { 回.状态 = 组.empty() ? 判::材料缺失 : 判::重复; return nullptr; }
    auto* 边 = 组[0].全项 ? std::get_if<外部关系>(&*组[0].全项) : nullptr;
    if (!边 || 边->类型 != 边类::父子 || 边->编码 != 组[0].编码 || 边->编码 == 稳定码{}
        || 边->源 == 边->目标 || 边->目标 == 稳定码{} || 边->源 == 稳定码{}) {
        回.状态 = 判::损坏;
        return nullptr;
    }
    return 边;
}

const 直接值* 取值(const std::vector<命中>& 组, const 稳定码& 点, const 稳定码& 键, 答& 回) {
    if (组.size() != 1) { 回.状态 = 组.empty() ? 判::材料缺失 : 判::重复; return nullptr; }
    auto* 字 = 组[0].全项 ? std::get_if<字段关系>(&*组[0].全项) : nullptr;
    auto* 值 = 字 ? std::get_if<直接值>(&字->内容) : nullptr;
    if (!值 || 字->编码 != 组[0].编码 || 字->编码 == 稳定码{} || 字->宿主 != 点 || 字->键 != 键) {
        回.状态 = 判::损坏;
        return nullptr;
    }
    return 值;
}
} // namespace 条文内部

答 重构_不可变材料类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = false;
    首建_ = 方式 == 重构_引导方式::受控首建;
    return 受理<答>([&](答& 回) { 就绪_ = 初始化键(库_, 方式, 标记, 键_, 回); });
}

bool 重构_不可变材料类::收取(std::span<重构_条文> 项组, 答& 回, 变化组* 保护, std::int64_t 接入角色) const {
    if (!就绪_) { 回.状态 = 判::未初始化; return false; }
    读取请求 求;
    for (const auto& 项 : 项组) {
        if (项.用途 == 款::接入原文 && 接入角色 >= 接入基数) {
            求.项.push_back(读取项{邻接项{键_[1], 方向::出向, 边类::父子, 接入角色}});
            continue;
        }
        if (!有效款(项.用途)) { 回.状态 = 判::输入非法; return false; }
        求.项.push_back(范围(键_[1], 项.用途));
    }
    读取结果 读;
    if (!取(库_, 求, 读, 回)) return false;
    for (std::size_t i = 0; i < 项组.size(); ++i) {
        if (读.逐项[i].empty()) {
            if(保护 && 项组.size()==1)保护->前提.emplace_back(集合要求{求.项[i],std::vector<记录>{},false});
            回.状态 = 判::未找到;
            return false;
        }
        auto* 边 = 取边(读.逐项[i], 回);
        if (!边) return false;
        auto& 项 = 项组[i];
        项.身份 = {边->目标};
        项.归属边 = 边->编码;
        求.项.push_back(读取项{邻接项{边->目标, 方向::出向, 边类::父子, 来源角色}});
    }
    const auto 数 = 项组.size();
    if (!取(库_, 求, 读, 回)) return false;
    for (std::size_t i = 0; i < 数; ++i) {
        auto* 边 = 取边(读.逐项[数+i], 回);
        if (!边) return false;
        auto& 项 = 项组[i];
        项.来源.节点 = 边->目标;
        项.来源边 = 边->编码;
        const auto& 点 = 项.身份.编码;
        const auto& 源 = 项.来源.节点;
        for (const auto& 对象 : {点, 源}) {
            求.项.push_back(读取项{邻接项{对象, 方向::入向, 边类::父子}});
            求.项.push_back(读取项{宿主字段项{对象, 键_[0]}});
        }
        for (std::size_t j = 5; j <= 13; ++j)
            求.项.push_back(读取项{宿主字段项{j < 10 ? 点 : 源, 键_[j]}});
    }
    if (保护 ? !取保护(库_, 求, 读, *保护, 回) : !取(库_, 求, 读, 回)) return false;
    const auto& 组 = 读.逐项;
    std::size_t 位 = 数*2;
    for (std::size_t i = 0; i < 数; ++i, 位 += 13) {
        auto& 项 = 项组[i];
        const bool 接入 = 项.用途 == 款::接入原文;
        const auto& 点 = 项.身份.编码;
        const auto& 源 = 项.来源.节点;
        auto* 父 = 取边(组[i], 回);
        if (!父) return false;
        auto* 子 = 取边(组[数+i], 回);
        if (!子) return false;
        auto* 入 = 取边(组.at(位), 回);
        if (!入) return false;
        auto* 来 = 取边(组.at(位+2), 回);
        if (!来) return false;
        if (*父 != *入 || *子 != *来 || *父 != 外部关系{项.归属边, 键_[1], 点, 边类::父子, 接入 ? 接入角色 : 批准角色(项.用途)}
            || *子 != 外部关系{项.来源边, 点, 源, 边类::父子, 来源角色}) { 回.状态 = 判::前提变化; return false; }
        if (!核引用(组.at(位+1), 点, 键_[0], 键_[2], 回) || !核引用(组.at(位+3), 源, 键_[0], 键_[3], 回)
            || !核引用(组.at(位+4), 点, 键_[5], 键_[4], 回)) return false;
        auto 字 = [&](std::size_t j) { return 取值(组.at(位+j-1), j<10 ? 点 : 源, 键_[j], 回); };
        auto 核 = [&](std::size_t j, 直接值 预期) {
            auto* 值 = 字(j);
            if (!值) return false;
            if (*值 != 预期) { 回.状态 = 判::损坏; return false; }
            return true;
        };
        依据 据{};
        if (接入) {
            auto 字符 = [&](std::size_t j) -> const std::string* {
                auto 项值 = 字(j);
                if (!项值) return nullptr;
                auto 串 = std::get_if<std::string>(项值);
                if (!串) 回.状态 = 判::损坏;
                return 串;
            };
            auto 长 = 字(6);
            if (!长) return false;
            auto 量 = std::get_if<std::int64_t>(长);
            auto 名 = 字符(10);
            if (!名) return false;
            auto 版 = 字符(12);
            if (!版) return false;
            auto 摘 = 字符(7);
            if (!摘) return false;
            if (!量 || *量 < 0 || !具名(*名) || !具名(*版) || 角色号(*摘) != 接入角色) {
                回.状态 = 判::损坏; return false;
            }
            auto 类=字符(11);
            if (!类) return false;
            auto 行值=字(13);
            if (!行值) return false;
            auto* 行=std::get_if<std::int64_t>(行值);
            if (!行 || *行<1) { 回.状态=判::损坏; return false; }
            if (*类==固定) 项.用途=款::固定词面;
            据 = {名->c_str(), *类==固定 ? 固定 : 对齐, 版->c_str(), *类==固定 ? *行 : 1, *量, 摘->c_str(), 摘->c_str()};
        } else {
            据 = 批准[static_cast<int>(项.用途)];
            // 既有不可变来源按当时正式版本核原区段。新登记仅使用当前批准表。
            if (项.用途 >= 款::交互词面 && 项.用途 <= 款::参与词面) {
                auto* 版值 = 字(12);
                if (!版值) return false;
                auto* 版 = std::get_if<std::string>(版值);
                constexpr auto 已发版 = "b2454d94aee7b43eccf11046cce0d72e0b7fd609";
                if (版 && *版 == 已发版) {
                    constexpr std::array 原区段{"LF:20306-20315/7665-7668", "LF:21263-21275/7984-7988", "LF:20483-20498/7724-7729"};
                    据.条款 = 原区段[static_cast<std::size_t>(项.用途) - static_cast<std::size_t>(款::交互词面)];
                    据.版本 = 已发版;
                    据.整文摘要 = "DFC477012ADBF75619F9CD49EA5525A18836B6FF488C11EE648A31934F8C831E";
                }
            }
        }
        if (!核(6, 据.长) || !核(7, std::string(据.摘要)) || !核(10, std::string(据.文档))
            || !核(11, std::string(据.条款)) || !核(12, std::string(据.版本)) || !核(13, 据.行)) return false;
        auto* 文值 = 字(8);
        if (!文值) return false;
        auto* 时值 = 字(9);
        if (!时值) return false;
        auto* 文 = std::get_if<std::string>(文值);
        auto* 时 = std::get_if<std::int64_t>(时值);
        if (!文 || (项.用途==款::固定词面 && !词面合法(*文)) || (接入 && !合法文本(*文)) || !时 || *时 <= 0 || 文->size() != static_cast<std::size_t>(据.长)) {
            回.状态 = 判::损坏;
            return false;
        }
        if (!指纹(*文, 据.摘要, 回, 判::内部不一致)) return false;
        项.格式 = 键_[4];
        项.来源 = {源, 据.文档, 据.条款, 据.版本, 据.行};
        项.字节数 = 据.长;
        项.创建UTC纳秒 = *时;
        项.摘要 = 据.摘要;
        项.原文 = *文;
    }
    return true;
}

重构_材料结果 重构_不可变材料类::读取原文(款 条) const noexcept {
    return 受理<重构_材料结果>([&](重构_材料结果& 回) {
        重构_条文 项{};
        项.用途 = 条;
        回.步骤 = 步::定位;
        if (!收取({&项, 1}, 回)) return;
        回.信息 = std::move(项);
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

重构_合同结果 重构_不可变材料类::读取规范化合同() const noexcept {
    return 受理<重构_合同结果>([&](重构_合同结果& 回) {
        std::array<重构_条文,3> 项{};
        项[0].用途 = 款::字节精确;
        项[1].用途 = 款::词面限制;
        项[2].用途 = 款::语言登记;
        回.步骤 = 步::定位;
        if (!收取(项, 回)) {
            if (回.状态 == 判::未找到) 回.状态 = 判::材料缺失;
            return;
        }
        回.信息 = 重构_规范化合同{std::move(项[0]), std::move(项[1]), std::move(项[2])};
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

重构_材料结果 重构_不可变材料类::获取材料(重构_材料身份 身份) const noexcept {
    return 受理<重构_材料结果>([&](重构_材料结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        if (身份.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
        回.步骤 = 步::定位;
        读取请求 求;
        求.项 = {读取项{按码项{种类::节点, 身份.编码}}, 读取项{邻接项{身份.编码, 方向::入向, 边类::父子}}};
        读取结果 读;
        if (!取(库_, 求, 读, 回)) return;
        if (读.逐项[0].empty()) { 回.状态 = 判::未找到; return; }
        if (读.逐项[1].empty()) { 回.状态 = 判::非本类; return; }
        auto* 边 = 取边(读.逐项[1], 回);
        if (!边) return;
        if (边->源 == 键_[1] && 边->角色 >= 接入基数) {
            重构_条文 项{};
            项.用途 = 款::接入原文;
            if (!收取({&项, 1}, 回, nullptr, 边->角色)) return;
            if (项.身份.编码 != 身份.编码) { 回.状态 = 判::前提变化; return; }
            回.信息 = std::move(项);
            回.状态 = 判::已读;
            回.步骤 = 步::交付;
            return;
        }
        if(边->源!=键_[1]){回.状态=判::非本类;return;}
        const auto 位=边->角色;
        if(位>=首项 && 位<=批准角色(款::种子标准))回=读取原文(static_cast<款>(位-首项));
        else if(位>=批准角色(款::组成词面) && 位<=批准角色(款::参与词面))
            回=读取原文(static_cast<款>(位-批准角色(款::组成词面)+static_cast<int>(款::组成词面)));
        else{回.状态=判::非本类;return;}
        if (回.信息 && 回.信息->身份.编码 != 身份.编码) { 回.信息.reset(); 回.状态 = 判::前提变化; }
    });
}

bool 重构_不可变材料类::发表原文(const 读取项& 范围项, std::int64_t 角色, const 重构_条文& 据, 答& 回) {
    变化组 组;
    组.前提.emplace_back(集合要求{范围项, std::vector<记录>{}, true});
    读取结果 读;
    读取请求 据求;
    for (auto 名 : 标记) 据求.项.push_back(标记项(名));
    if (!取保护(库_, 据求, 读, 组, 回)) return false;
    for (std::size_t i = 0; i < 键_.size(); ++i)
        if (!正确标记(读.逐项[i], 标记[i], 键_[i], 回)) return false;
    auto 时 = 创建时间();
    if (时 <= 0) { 回.状态 = 判::内部不一致; return false; }
    const 本片位置 本{0}, 源{1};
    组.项.push_back(变化项{新节点{端点{键_[1]}, 角色}});
    组.项.push_back(变化项{新节点{端点{本}, 来源角色}});
    组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[2]}}});
    组.项.push_back(变化项{新字段{源, 键_[0], 端点{键_[3]}}});
    组.项.push_back(变化项{新字段{本, 键_[5], 端点{键_[4]}}});
    auto 写 = [&](std::size_t j, 直接值 值) {
        组.项.push_back(变化项{新字段{j < 10 ? 本 : 源, 键_[j], std::move(值)}});
    };
    写(6, 据.字节数);
    写(7, std::string(据.摘要));
    写(8, 据.原文);
    写(9, 时);
    写(10, std::string(据.来源.文档));
    写(11, std::string(据.来源.条款));
    写(12, std::string(据.来源.版本));
    写(13, 据.来源.行);
    回.步骤 = 步::发布;
    const auto 数 = 组.项.size();
    if (!核发表(库_.发布({std::move(组)}), 数, 回)) return false;
    return true;
}

重构_材料结果 重构_不可变材料类::登记接入原文(const 重构_原文交付& 入) noexcept {
    return 取得接入(入,0);
}

namespace {
bool 计算词面摘要(std::string_view 文,std::string& 摘,答& 回) {
    unsigned char 输出[32]{};
    if (BCryptHash(BCRYPT_SHA256_ALG_HANDLE,nullptr,0,
        reinterpret_cast<PUCHAR>(const_cast<char*>(文.data())),static_cast<ULONG>(文.size()),输出,sizeof(输出))<0) {
        回.状态=判::资源失败; return false;
    }
    constexpr char 表[]="0123456789ABCDEF";
    摘.clear();
    for (auto 字 : 输出) { 摘+=表[字>>4]; 摘+=表[字&15]; }
    return true;
}
}

重构_材料结果 重构_不可变材料类::接收解析原件(std::string_view 名,std::string_view 文) noexcept {
    return 受理<重构_材料结果>([&](重构_材料结果& 回){
        if(文.empty() || 文.size()>ULONG_MAX){回.状态=判::输入非法;return;}
        std::string 摘;
        if(!计算词面摘要(文,摘,回))return;
        回=登记接入原文({std::string(名),"7230-v1",摘,static_cast<std::int64_t>(文.size()),文});
    });
}

重构_材料结果 重构_不可变材料类::查词面(std::string_view 文,变化组* 保护) const noexcept {
    return 受理<重构_材料结果>([&](重构_材料结果& 回){
        if(!就绪_){回.状态=判::未初始化;return;}
        if(!词面合法(文) || !合法文本(文)){回.状态=判::输入非法;return;}
        std::string 摘;
        if(!计算词面摘要(文,摘,回))return;
        重构_条文 项{};
        项.用途=款::接入原文;
        for(std::size_t i=0;i<std::size(批准);++i){
            if(摘==批准[i].摘要){项.用途=static_cast<款>(i);break;}
        }
        回.步骤=步::定位;
        if(!收取({&项,1},回,保护,角色号(摘)))return;
        if(项.摘要!=摘){回.状态=判::引用冲突;return;}
        if(项.原文!=文){回.状态=判::内部不一致;return;}
        if(!可作词面(项.用途)){
            回.状态=判::未找到;return;
        }
        回.信息=std::move(项);
        回.状态=判::已读;
        回.步骤=步::交付;
    });
}

重构_材料结果 重构_不可变材料类::取声明词面(std::string_view 文档, std::string_view 版本,
    std::int64_t 位, std::string_view 文, bool 建) noexcept {
    return 受理<重构_材料结果>([&](重构_材料结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        if (位 <= 0 || !具名(文档) || !具名(版本) || !词面合法(文) || !合法文本(文) ||
            文.size() > std::numeric_limits<ULONG>::max()) { 回.状态 = 判::输入非法; return; }
        if (!建) { 回 = 查词面(文, nullptr); return; }
        if (!首建_) { 回.状态 = 判::范围未开放; return; }
        std::string 摘;
        if (!计算词面摘要(文, 摘, 回)) return;
        回 = 取得接入({std::string{文档}, std::string{版本}, 摘, static_cast<std::int64_t>(文.size()), 文}, 位);
        if (回.信息 && !可作词面(回.信息->用途)) {
            回.信息.reset();
            失败(回, 判::引用冲突);
        }
    });
}

重构_材料结果 重构_不可变材料类::取得词面(const 重构_条文& 据,std::int64_t 行,std::string_view 文) noexcept {
    return 受理<重构_材料结果>([&](重构_材料结果& 回) {
        if (据.用途!=款::接入原文) { 回.状态=判::输入非法; return; }
        回=取声明词面(据.来源.文档,据.来源.版本,行,文,首建_);
    });
}

重构_材料结果 重构_不可变材料类::取得接入(const 重构_原文交付& 入,std::int64_t 行) noexcept {
    return 受理<重构_材料结果>([&](重构_材料结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        const auto 角色 = 角色号(入.摘要);
        if (!角色 || !具名(入.文档) || !具名(入.版本) || 入.字节数 < 0 ||
            入.原始字节.size() != static_cast<std::size_t>(入.字节数) || !合法文本(入.原始字节)) {
            回.状态 = 判::输入非法; return;
        }
        if (!指纹(入.原始字节, 入.摘要.c_str(), 回, 判::输入非法)) return;
        for (std::size_t i = 0; i < std::size(批准); ++i) if (入.摘要 == 批准[i].摘要) {
            回 = 读取原文(static_cast<款>(i));
            if (回.信息) {
                if (回.信息->原文 != 入.原始字节) { 回.信息.reset(); 回.状态 = 判::内部不一致; }
                else 回.状态 = 判::复用;
            } else if (回.状态 == 判::未找到) 回.状态 = 判::材料缺失;
            return;
        }
        回.步骤 = 步::定位;
        读取请求 求;
        求.项.push_back(读取项{邻接项{键_[1], 方向::出向, 边类::父子, 角色}});
        读取结果 读;
        if (!取(库_, 求, 读, 回)) return;
        bool 新 = 读.逐项.front().empty();
        if (新) {
            重构_条文 据{};
            据.字节数 = 入.字节数;
            据.摘要 = 入.摘要;
            据.原文 = 入.原始字节;
            if (行 && !首建_) { 回.状态=判::未找到; return; }
            据.来源 = {{}, 入.文档, 行 ? 固定 : 对齐, 入.版本, 行 ? 行 : 1};
            if (!发表原文(求.项.front(), 角色, 据, 回)) return;
        }
        重构_条文 项{};
        项.用途 = 款::接入原文;
        回.步骤 = 步::独读;
        if (!收取({&项, 1}, 回, nullptr, 角色)) {
            if (回.状态 != 判::已发表读回失败) 失败(回, 回.状态);
            return;
        }
        if (项.摘要 != 入.摘要) { 失败(回, 判::引用冲突); return; }
        if (项.原文 != 入.原始字节 || (新 && (项.身份.编码 != 回.发表->映射.at(0).编码 ||
            项.来源.节点 != 回.发表->映射.at(1).编码 || 项.来源.文档 != 入.文档 ||
            项.来源.版本 != 入.版本))) { 失败(回, 判::内部不一致); return; }
        回.信息 = std::move(项);
        回.状态 = 新 ? 判::新建 : 判::复用;
        回.步骤 = 步::交付;
    });
}

重构_材料结果 重构_不可变材料类::登记原文(款 条, std::string_view 文档) noexcept {
    return 受理<重构_材料结果>([&](重构_材料结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        if (!有效款(条)) { 回.状态 = 判::输入非法; return; }
        const auto& 据 = 批准[static_cast<int>(条)];
        std::string 文;
        if (!核文(文档, 据, 文, 回)) return;
        回.步骤 = 步::定位;
        读取请求 求;
        求.项.push_back(范围(键_[1], 条));
        读取结果 读;
        if (!取(库_, 求, 读, 回)) return;
        const bool 新 = 读.逐项[0].empty();
        if (新) {
            if (!首建_) { 回.状态 = 判::材料缺失; return; }
            重构_条文 项{};
            项.字节数 = 据.长;
            项.摘要 = 据.摘要;
            项.原文 = 文;
            项.来源 = {{}, 据.文档, 据.条款, 据.版本, 据.行};
            if (!发表原文(求.项.front(), 批准角色(条), 项, 回)) return;
        }
        重构_条文 项{};
        项.用途 = 条;
        if (!收取({&项, 1}, 回)) {
            if (回.状态 != 判::已发表读回失败) 失败(回, 回.状态 == 判::未找到 ? 判::前提变化 : 回.状态);
            return;
        }
        if (项.原文 != 文) { 失败(回, 判::内部不一致); return; }
        if (新) {
            const auto& 映 = 回.发表->映射;
            if (映[0].编码 != 项.身份.编码 || 映[0].父边 != 项.归属边 ||
                映[1].编码 != 项.来源.节点 || 映[1].父边 != 项.来源边) { 失败(回, 判::内部不一致); return; }
        }
        回.信息 = std::move(项);
        回.状态 = 新 ? 判::新建 : 判::复用;
        回.步骤 = 步::交付;
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
重构_材料结果 重构_不可变材料类::取声明原文(std::string_view 证,std::string_view 文,bool 建,变化组* 共同) noexcept {
    return 受理<重构_材料结果>([&](重构_材料结果& 回){
        if(!就绪_){回.状态=判::未初始化;return;}
        if(!具名(证) || 文.empty() || !合法文本(文) || 文.size()>std::numeric_limits<ULONG>::max()){
            回.状态=判::输入非法;return;
        }
        std::string 摘;
        if(!计算词面摘要(文,摘,回))return;
        if(建){
            if(!首建_ || 共同){回.状态=判::范围未开放;return;}
            回=登记接入原文({std::string{证},"经确认先天定义",摘,static_cast<std::int64_t>(文.size()),文});
        }else{
            重构_条文 项{};
            项.用途=款::接入原文;
            if(!收取({&项,1},回,共同,角色号(摘)))return;
            回.信息=std::move(项);
            回.状态=判::已读;回.步骤=步::交付;
        }
        if(回.信息 && (回.信息->用途!=款::接入原文 || 回.信息->摘要!=摘 || 回.信息->原文!=文)){
            回.信息.reset();失败(回,判::引用冲突);
        }
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
读取项 重构_不可变材料类::摘要范围(稳定码 源) const {
    return 读取项{宿主字段项{源,键_[7]}};
}

bool 重构_不可变材料类::核材料类型(const std::vector<命中>& 行,稳定码 源,稳定码 类,答& 回) const {
    return 核引用(行,源,类,键_[2],回);
}

bool 重构_不可变材料类::核摘要(const std::vector<命中>& 行,稳定码 源,std::string_view 期,判 不符,答& 回) const {
    auto* 值=条文内部::取值(行,源,键_[7],回);
    if(!值)return false;
    auto* 摘=std::get_if<std::string>(值);
    if(!摘 || 摘->size()!=64 || (!期.empty() && *摘!=期)){回.状态=不符;return false;}
    return true;
}

bool 重构_不可变材料类::核原文出处(稳定码 源,稳定码 类,std::string_view 期,变化组& 组,答& 回) const {
    读取请求 求{{读取项{宿主字段项{源,类}},摘要范围(源)}};
    读取结果 读;
    return 取保护(库_,求,读,组,回) && 核材料类型(读.逐项.at(0),源,类,回)
        && 核摘要(读.逐项.at(1),源,期,判::损坏,回);
}
}
