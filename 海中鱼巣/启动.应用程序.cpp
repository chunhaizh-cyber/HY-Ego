#include "启动.应用程序.h"

#include "业务/自检.服务权限登记.h"
#include "业务/自检.当前内存结构.h"
#include "业务/自检.限定I64需求目标.h"
#include "启动.程序运行宿主.h"
#include "装配.普通应用.h"
#include "界面/宿主.网页对话.h"
#include "核心/日志系统.h"
#include "核心/基础数据集.h"

#include "核心/基础数据集.持久存储.h"

#include <shlobj.h>
#include <algorithm>
#include <array>
#include <memory>
#include <optional>
#include <string_view>
#include <system_error>
#include <chrono>
#include <sstream>
#include <thread>

namespace 海中鱼巣 {
namespace {

template<class 写入函数>
void 记录启动返回(const wchar_t* 阶段, 写入函数 写入) noexcept {
    try {
        std::wostringstream 文本;
        写入(文本);
        (void)记录运行日志(L"普通启动", 阶段, 文本.str());
    } catch (...) { /* 观察失败不改变已有返回和收尾。 */ }
}

auto 启动观察耗时(std::chrono::steady_clock::time_point 起点) noexcept {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - 起点).count();
}

void 记录治理返回(const wchar_t* 阶段, const 普通应用治理操作结果& 结果) noexcept {
    记录启动返回(阶段, [&](auto& 文本) {
        文本 << L"普通应用治理操作状态=" << static_cast<int>(结果.状态)
            << L"；成功=" << 结果.成功();
        if (结果.任务管理) {
            文本 << L"；新任务管理操作状态=" << static_cast<int>(结果.任务管理->状态)
                << L"；新任务管理生命周期=" << static_cast<int>(结果.任务管理->生命周期);
        } else { 文本 << L"；任务管理=无返回材料"; }
        if (结果.自我线程) {
            文本 << L"；新自我线程操作状态=" << static_cast<int>(结果.自我线程->状态)
                << L"；新自我线程生命周期=" << static_cast<int>(结果.自我线程->生命周期);
        } else { 文本 << L"；自我线程=无返回材料"; }
    });
}

程序失败阶段 装配失败阶段(普通应用装配状态 状态) noexcept {
    switch (状态) {
    case 普通应用装配状态::世界树初始化失败:
        return 程序失败阶段::现实世界树根初始化;
    case 普通应用装配状态::自我初始化失败:
        return 程序失败阶段::自我线程初始化;
    default:
        return 程序失败阶段::普通应用装配;
    }
}

struct 普通上下文作用域回收 final {
    ~普通上下文作用域回收() {
        记录启动返回(L"上下文回收开始", [](auto& 文本) { 文本 << L"即将执行原有最终回收"; });
        回收普通应用上下文();
        记录启动返回(L"上下文回收结束", [](auto& 文本) { 文本 << L"原有最终回收已返回"; });
    }
};

// 用户目录由系统提供。隔离宿主只可替换两个父目录，不提供首建意图或身份。
std::wstring 取系统根(REFKNOWNFOLDERID 位置) {
    PWSTR 原值 = nullptr;
    const auto 结果 = SHGetKnownFolderPath(位置, KF_FLAG_DONT_VERIFY, nullptr, &原值);
    std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> 保管(原值, &CoTaskMemFree);
    if (FAILED(结果) || !原值 || !*原值)
        throw std::system_error(FAILED(结果) ? static_cast<int>(结果) : ERROR_PATH_NOT_FOUND,
            std::system_category(), "读取用户目录");
    return 原值;
}

std::optional<std::wstring> 取进程项(const wchar_t* 名) {
    SetLastError(ERROR_SUCCESS);
    const auto n = GetEnvironmentVariableW(名, nullptr, 0);
    if (!n && GetLastError() == ERROR_ENVVAR_NOT_FOUND) return std::nullopt;
    if (n < 2 || n > 32767)
        throw std::system_error(ERROR_INVALID_DATA, std::system_category(), "宿主配置为空或过长");
    std::wstring 值(n, L'\0');
    if (GetEnvironmentVariableW(名, 值.data(), n) != n - 1)
        throw std::system_error(ERROR_INVALID_DATA, std::system_category(), "读取时宿主配置变化");
    值.resize(n - 1);
    return 值;
}

// 只有父目录已在且最末一项明确不存在才返回 false。随后由目录租约逐级固定实际对象。
bool 核对启动目录(const std::wstring& 路径) {
    if (路径.size() < 4 || 路径.size() > 32000 || 路径[1] != L':' || 路径[2] != L'\\'
        || !((路径[0] >= L'A' && 路径[0] <= L'Z') || (路径[0] >= L'a' && 路径[0] <= L'z'))
        || GetDriveTypeW(路径.substr(0, 3).c_str()) != DRIVE_FIXED)
        throw std::system_error(ERROR_BAD_PATHNAME, std::system_category(), "启动位置不是固定盘绝对路径");
    for (std::size_t i = 3;;) {
        const auto end = 路径.find(L'\\', i);
        const auto 分量 = std::wstring_view(路径).substr(i, end - i);
        if (分量.empty() || 分量.back() == L'.' || 分量.back() == L' '
            || 分量.find_first_of(L"<>:\"|?*/") != 分量.npos)
            throw std::system_error(ERROR_BAD_PATHNAME, std::system_category(), "启动路径分量无效");
        const auto 属性 = GetFileAttributesW((L"\\\\?\\" + 路径.substr(0, end)).c_str());
        if (属性 == INVALID_FILE_ATTRIBUTES) {
            const auto 错误 = GetLastError();
            if (end == 路径.npos && 错误 == ERROR_FILE_NOT_FOUND) return false;
            throw std::system_error(static_cast<int>(错误), std::system_category(), "启动目录无法确认");
        }
        if (!(属性 & FILE_ATTRIBUTE_DIRECTORY) || (属性 & FILE_ATTRIBUTE_REPARSE_POINT))
            throw std::system_error(ERROR_ACCESS_DENIED, std::system_category(), "启动位置不是独立普通目录");
        if (end == 路径.npos) return true;
        i = end + 1;
    }
}

constexpr std::array<std::uint8_t, 8> 定位版本{'H','Y','H','O','M','E',1,0};

持久存储::字节组 编码定位(const 数据集打开请求& 请求) {
    static_assert(sizeof(wchar_t) == 2);
    持久存储::字节组 内容(定位版本.begin(), 定位版本.end());
    内容.insert(内容.end(), 请求.预期标识.begin(), 请求.预期标识.end());
    for (auto c : 请求.绝对目录) {
        内容.push_back(static_cast<std::uint8_t>(c));
        内容.push_back(static_cast<std::uint8_t>(c >> 8));
    }
    const auto 校验 = 持久存储::摘要(内容);
    内容.insert(内容.end(), 校验.begin(), 校验.end());
    return 内容;
}

bool 路径交叠(const std::wstring& a, const std::wstring& b) {
    if (a.size() > 32000 || b.size() > 32000 || a.empty() || b.empty())
        throw std::system_error(ERROR_BAD_PATHNAME, std::system_category(), "用户位置长度无效");
    const auto n = (std::min)(a.size(), b.size());
    const auto 长度 = static_cast<int>(n);
    const auto 结果 = CompareStringOrdinal(a.data(), 长度, b.data(), 长度, TRUE);
    if (!结果) throw std::system_error(ERROR_INVALID_DATA, std::system_category(), "无法核对用户位置");
    return 结果 == CSTR_EQUAL && (a.size() == b.size()
        || (a.size() > n ? a[n] : b[n]) == L'\\');
}

数据集打开请求 取得自动定位(bool 必须隔离, 网页地址输出& 地址输出, std::optional<持久存储::目录租约>& 租约, const wchar_t*& 阶段) {
    阶段 = L"旧手配冲突";
    for (const auto* 名 : { L"HY_EGO_DATASET_MODE", L"HY_EGO_DATASET_PATH", L"HY_EGO_DATASET_ID" })
        if (取进程项(名))
            throw std::system_error(ERROR_INVALID_PARAMETER, std::system_category(), "不接受手工指定数据集");
    阶段 = L"解析用户范围";
    const auto 隔离 = 取进程项(L"HY_EGO_ISOLATED_ROOT");
    地址输出 = 隔离 ? 网页地址输出::仅浏览器 : 网页地址输出::普通旁路;
    if (必须隔离 && !隔离)
        throw std::system_error(ERROR_ACCESS_DENIED, std::system_category(), "隔离运行缺少独立位置");

    // 隔离时仅从系统取路径作排除检查，不访问普通用户的定位件或数据。
    auto 用户定位 = 取系统根(FOLDERID_Profile) + L"\\.HY-Ego";
    auto 用户数据 = 取系统根(FOLDERID_LocalAppData) + L"\\HY-Ego";
    std::replace(用户定位.begin(), 用户定位.end(), L'/', L'\\');
    std::replace(用户数据.begin(), 用户数据.end(), L'/', L'\\');
    auto 定位目录 = 用户定位;
    数据集打开请求 请求;
    请求.绝对目录 = 用户数据;
    if (隔离) {
        阶段 = L"排除隔离目录重叠";
        auto 根 = *隔离;
        std::replace(根.begin(), 根.end(), L'/', L'\\');
        if (路径交叠(根, 用户定位) || 路径交叠(根, 用户数据))
            throw std::system_error(ERROR_ACCESS_DENIED, std::system_category(), "隔离根触及用户位置");
        定位目录 = 根 + L"\\profile\\.HY-Ego";
        请求.绝对目录 = 根 + L"\\local\\HY-Ego";
    }
    if (路径交叠(定位目录, 请求.绝对目录))
        throw std::system_error(ERROR_ACCESS_DENIED, std::system_category(), "启动位置不能重叠");
    阶段 = L"核验定位及数据目录";
    const bool 有定位 = 核对启动目录(定位目录);
    const bool 有库 = 核对启动目录(请求.绝对目录);
    if (有定位 != 有库) {
        阶段 = 有定位 ? L"原数据目录丢失" : L"原定位目录丢失";
        throw std::system_error(ERROR_PATH_NOT_FOUND, std::system_category(), "启动位置不成对");
    }

    阶段 = L"取得独占定位租约";
    租约.emplace(定位目录, !有定位);
    if (!有定位) {
        阶段 = L"首建前复核";
        if (核对启动目录(请求.绝对目录))
            throw std::system_error(ERROR_ALREADY_EXISTS, std::system_category(), "数据目录已出现");
        请求.预期标识 = 持久存储::新标识();
        阶段 = L"独占发表定位";
        bool 可能已切换 = false;
        租约->发布头(编码定位(请求), true, 可能已切换);
    }

    // 不解码外来路径。按已选系统位置复编，并精确核对版本、身份、路径、长度和摘要。
    阶段 = L"独读定位凭据";
    const auto 长度 = 定位版本.size() + 请求.预期标识.size()
        + 2 * 请求.绝对目录.size() + 持久存储::摘要值{}.size();
    const auto 实际 = 租约->读取(L"CURRENT", 长度);
    if (实际.size() != 长度)
        throw std::system_error(ERROR_INVALID_DATA, std::system_category(), "定位长度不符");
    if (有定位)
        std::copy_n(实际.data() + 定位版本.size(), 请求.预期标识.size(), 请求.预期标识.begin());
    if (请求.预期标识 == 基础数据集标识{} || 实际 != 编码定位(请求))
        throw std::system_error(ERROR_INVALID_DATA, std::system_category(), "定位身份或完整性不符");
    请求.意图 = 有定位 ? 数据集打开意图::重开 : 数据集打开意图::首建;
    记录启动返回(L"数据集自动定位", [&](auto& 文本) {
        文本 << (隔离 ? L"隔离" : L"当前用户") << (有定位 ? L" 原身份重开" : L" 首次建立") << L" 定位独读相符";
    });
    return 请求;
}

bool 关闭定位(std::optional<持久存储::目录租约>& 租约) {
    if (!租约) return true;
    try {
        租约->关闭();
        return true;
    } catch (const std::system_error& e) {
        记录启动返回(L"关闭定位失败", [&](auto& 文本) { 文本 << L"系统错误=" << e.code().value(); });
        return false;
    }
}

bool 记录数据集阶段(const wchar_t* 名称, const 数据集存储结果& 结果) noexcept {
    记录启动返回(名称, [&](auto& 文本) {
        文本 << L"状态=" << static_cast<int>(结果.状态) << L" 阶段=" << static_cast<int>(结果.阶段)
            << L" 系统错误=" << 结果.系统错误 << L" 位置=" << 结果.文件位置;
    });
    return 结果.状态 == 数据集存储状态::已完成;
}

程序运行结果 运行停门装配及宿主(const 启动选项& 选项, bool 重开, 网页地址输出 地址输出);

程序运行结果 运行新版普通程序(const 启动选项& 选项) {
    if (!选项.验证当前内存结构用例.empty()) {
        const bool 通过 = 运行当前内存结构工程验证(选项.验证当前内存结构用例);
        return {选项.模式, 通过 ? 程序运行状态::已完成 : 程序运行状态::初始化失败,
            通过 ? 程序失败阶段::无 : 程序失败阶段::普通应用装配};
    }
    if (选项.验证限定I64需求目标) {
        const bool 通过 = 运行限定I64需求目标准入验证();
        return {选项.模式, 通过 ? 程序运行状态::已完成 : 程序运行状态::初始化失败,
            通过 ? 程序失败阶段::无 : 程序失败阶段::普通应用装配};
    }
    if (选项.验证服务权限登记) {
        const bool 通过 = 运行服务权限登记工程验证();
        return {选项.模式, 通过 ? 程序运行状态::已完成 : 程序运行状态::初始化失败,
            通过 ? 程序失败阶段::无 : 程序失败阶段::普通应用装配};
    }
    const 程序运行结果 失败{选项.模式, 程序运行状态::初始化失败, 程序失败阶段::普通应用装配};
    std::optional<持久存储::目录租约> 租约;
    auto 地址输出 = 网页地址输出::仅浏览器;
    const wchar_t* 阶段 = L"自动定位";
    数据集打开请求 请求;
    try {
        请求 = 取得自动定位(选项.验证同窗需求主体, 地址输出, 租约, 阶段);
    } catch (const std::system_error& e) {
        记录启动返回(L"数据集定位拒绝", [&](auto& 文本) { 文本 << 阶段 << L" 系统错误=" << e.code().value(); });
        关闭定位(租约);
        return 失败;
    } catch (...) {
        关闭定位(租约);
        throw;
    }
    const auto 打开 = 全局基础数据集.打开(请求);
    if (!记录数据集阶段(L"指定数据集打开", 打开.结果)) {
        关闭定位(租约);
        return 失败;
    }
    auto 结果 = 失败;
    try {
        if (请求.意图 == 数据集打开意图::重开 && !打开.已核收) {
            记录启动返回(L"停门", [](auto& 文本) { 文本 << L"首建未完成核收，保留现场"; });
        } else {
            结果 = 运行停门装配及宿主(选项, 打开.已核收, 地址输出);
        }
    } catch (...) {
        记录数据集阶段(L"异常回收后关闭", 全局基础数据集.关闭());
        关闭定位(租约);
        throw;
    }
    const bool 已关闭 = 记录数据集阶段(L"数据集关闭", 全局基础数据集.关闭());
    return 关闭定位(租约) && 已关闭 ? 结果 : 失败;
}

程序运行结果 运行停门装配及宿主(const 启动选项& 选项, bool 重开, 网页地址输出 地址输出) {
    // 声明在宿主、停止信号等局部对象之前，逆序收尾时先结束宿主和回调，
    // 再销毁应用上下文；不能留到跨翻译单元全局服务的静态析构阶段。
    普通上下文作用域回收 上下文回收;
    const auto 模式 = 选项.模式;
    普通应用配置 配置;
    配置.重开已核收库 = 重开;
    配置.本次网页会话服务对象登录名 = 选项.本次网页会话服务对象登录名;
    const auto 装配起点 = std::chrono::steady_clock::now();
    记录启动返回(L"装配开始", [](auto& 文本) { 文本 << L"即将构造普通应用上下文"; });
    const auto 装配 = 构造普通应用上下文(配置);
    const bool 装配成功 = 装配.成功();
    记录启动返回(L"装配返回", [&](auto& 文本) {
        文本 << L"普通应用装配状态=" << static_cast<int>(装配.状态)
            << L"；成功=" << 装配成功 << L"；耗时毫秒=" << 启动观察耗时(装配起点);
    });
    if (!装配成功) {
        return {模式, 程序运行状态::装配失败,
            装配失败阶段(装配.状态)};
    }

    if (!装配.自我 || !装配.自我->自我存在 || !装配.自我->安全根需求
        || !装配.自我->服务根需求 || !装配.自我->完成服务需求 || !装配.第一权限人存在节点
        || !装配.自我->自我所在场景 || !装配.自我->服务对象特征节点)
        return {模式, 程序运行状态::装配失败, 程序失败阶段::普通应用装配};
    记录启动返回(L"停门装配身份", [&](auto& 文本) {
        文本 << L"重开=" << 重开 << L" 自我=" << 装配.自我->自我存在->值
            << L" 安全D=" << 装配.自我->安全根需求->值 << L" 服务D=" << 装配.自我->服务根需求->值
            << L" 结算D=" << 装配.自我->完成服务需求->值 << L" 场景=" << 装配.自我->自我所在场景->值
            << L" 服务对象F=" << 装配.自我->服务对象特征节点->值
            << L" 权限人=" << 装配.第一权限人存在节点->值;
    });
    if (!记录数据集阶段(L"停门核收", 全局基础数据集.核收首次引导()))
        return {模式, 程序运行状态::初始化失败, 程序失败阶段::普通应用装配};
    记录启动返回(L"数据集运行期保存", [](auto& 文本) {
        文本 << L"已暂停逐笔持久化，保留编码预留、检查点及正常关闭保存。异常退出可能丢失上次检查点后全部变化。";
    });
    bool 验证生产身份入站 = false;
    if (选项.验证同窗需求主体) {
        wchar_t 生产身份入站[2]{};
        验证生产身份入站 = GetEnvironmentVariableW(
            L"HY_EGO_VERIFY_IDENTITY_INBOUND_PRODUCTION", 生产身份入站, 2) == 1
            && 生产身份入站[0] == L'1';
        wchar_t 受控水温[2]{};
        if (GetEnvironmentVariableW(L"HY_EGO_VERIFY_ISOLATED_WATER_TARGET",受控水温,2)==1
            && (受控水温[0]==L'1' || 受控水温[0]==L'2')) {
            const bool 现代R126 = 受控水温[0] == L'2';
            if ((现代R126 && !验证生产身份入站) || !准备同窗需求水温隔离验证(现代R126))
                return {模式,程序运行状态::初始化失败,程序失败阶段::普通应用装配};
        }
    }

    auto 信号 = 安装程序停止信号();
    记录启动返回(L"停止信号安装返回", [&](auto& 文本) {
        文本 << L"停止信号安装状态=" << static_cast<int>(信号.状态)
            << L"；有租约=" << static_cast<bool>(信号.租约) << L"；成功=" << 信号.成功();
    });
    if (!信号.成功()) {
        return {模式, 程序运行状态::宿主失败,
            程序失败阶段::停止信号};
    }

    const auto 治理起点 = std::chrono::steady_clock::now();
    记录启动返回(L"治理启动开始", [](auto& 文本) { 文本 << L"即将启动管理与自我线程"; });
    const auto 治理 = 启动普通应用治理线程();
    记录治理返回(L"治理启动返回", 治理);
    记录启动返回(L"治理启动耗时", [&](auto& 文本) { 文本 << L"耗时毫秒=" << 启动观察耗时(治理起点); });
    if (!治理.成功()) {
        const auto 回收 = 停止并回收普通应用治理线程();
        记录治理返回(L"启动失败回收返回", 回收);
        return {模式, 程序运行状态::初始化失败,
            程序失败阶段::自我线程启动};
    }

    std::jthread 同窗主体验证;
    if (选项.验证同窗需求主体 && !验证生产身份入站) {
        同窗主体验证 = 启动同窗需求主体隔离验证();
        if (!同窗主体验证.joinable()) {
            (void)停止并回收普通应用治理线程();
            return {模式, 程序运行状态::初始化失败, 程序失败阶段::自我线程启动};
        }
    }
    程序运行结果 运行结果;
    if (模式 == 启动模式::普通控制面板) {
        const 网页服务输入回调组 服务输入{
            &开始普通应用网页会话,
            &结束普通应用网页会话,
            &查询普通应用服务目标选项,
            &预览普通应用服务要求,
            &读取普通应用服务要求预览,
            &确认普通应用服务要求,
            &提交普通应用部分服务要求,
            &读取普通应用部分服务要求,
            &通知普通应用接收事实已记录,
            &读取普通应用原文分界引文
        };
        记录启动返回(L"网页宿主开始", [](auto& 文本) { 文本 << L"即将调用本地网页对话宿主"; });
        const auto 网页宿主 = 运行本地网页对话宿主(
            信号.租约->停止请求, 取得普通应用网页外设运行回调(), 服务输入,
            取得普通应用控制面板回调(), 地址输出);
        记录启动返回(L"网页宿主返回", [&](auto& 文本) {
            文本 << L"网页对话宿主状态=" << static_cast<int>(网页宿主.状态)
                << L"；成功=" << 网页宿主.成功();
        });
        运行结果 = {模式,
            网页宿主.成功()
                ? 程序运行状态::已完成
                : 程序运行状态::宿主失败,
            网页宿主.成功()
                ? 程序失败阶段::无
                : 程序失败阶段::控制面板窗口};
    } else {
        运行结果 = 运行无窗口宿主(*信号.租约);
        运行结果.模式 = 模式;
        if (!运行结果.成功()) {
            运行结果.失败阶段 = 程序失败阶段::无窗口常驻;
        }
    }

    if (同窗主体验证.joinable()) {
        同窗主体验证.request_stop();
        同窗主体验证.join();
    }
    const auto 回收 = 停止并回收普通应用治理线程();
    记录治理返回(L"宿主结束回收返回", 回收);
    if (!回收.成功()) {
        return {模式, 程序运行状态::宿主失败,
            模式 == 启动模式::普通控制面板
                ? 程序失败阶段::自我线程启动
                : 程序失败阶段::无窗口常驻};
    }
    记录启动返回(L"普通程序返回", [&](auto& 文本) {
        文本 << L"程序运行状态=" << static_cast<int>(运行结果.状态)
            << L"；程序失败阶段=" << static_cast<int>(运行结果.失败阶段);
    });
    return 运行结果;
}

} // namespace

程序运行结果 运行海中鱼巣(const 启动选项& 选项) {
    if (!选项.本次网页会话服务对象登录名.empty()
        && 选项.模式 != 启动模式::普通控制面板) {
        return {选项.模式, 程序运行状态::启动模式拒绝,
            程序失败阶段::启动模式拒绝};
    }
    switch (选项.模式) {
    case 启动模式::普通控制面板:
    case 启动模式::无窗口常驻:
    case 启动模式::生产运行期:
        return 运行新版普通程序(选项);
    }
    return {选项.模式, 程序运行状态::启动模式拒绝,
        程序失败阶段::启动模式拒绝};
}

} // namespace 海中鱼巣
