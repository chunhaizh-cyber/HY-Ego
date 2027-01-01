#include "启动.应用程序.h"

#include "业务/自检.服务权限登记.h"
#include "业务/自检.当前内存结构.h"
#include "业务/自检.限定I64需求目标.h"
#include "启动.程序运行宿主.h"
#include "装配.普通应用.h"
#include "界面/宿主.网页对话.h"
#include "核心/日志系统.h"
#include "启动.新库装配.h"
#ifdef HY_EGO_ISOLATED_ASSEMBLY
#include "线程/新_任务管理线程类.h"
#include "业务/接收需求认知.服务.h"
#endif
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

struct 宿主库定位 {
    std::wstring 绝对目录;
    基础数据集标识 预期标识{};
    bool 重开{};
};
持久存储::字节组 编码定位(const 宿主库定位& 请求) {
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

宿主库定位 取得自动定位(bool 必须隔离, 网页地址输出& 地址输出, std::optional<持久存储::目录租约>& 租约, const wchar_t*& 阶段, bool 发布规则=false) {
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
    宿主库定位 请求;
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
    if(必须隔离 && 有定位==发布规则)
        throw std::system_error(ERROR_ACCESS_DENIED,std::system_category(),"发布只接受指定的新隔离库，重开不得重发");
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
    请求.重开 = 有定位;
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
#ifdef HY_EGO_ISOLATED_ASSEMBLY
    // 同一宿主的停门装配构建。缺隔离参数也不得退回普通库。
    const 程序运行结果 停止{选项.模式,程序运行状态::初始化失败,程序失败阶段::普通应用装配};
    if(选项.模式!=启动模式::普通控制面板 || !选项.本次网页会话服务对象登录名.empty() ||
       选项.验证服务权限登记 || 选项.验证同窗需求主体 || 选项.验证限定I64需求目标 ||
       !选项.验证当前内存结构用例.empty())return 停止;
    try {
        auto 宿=std::make_unique<重构_停门装配>();
        auto 回=宿->准备隔离首轮(普通应用配置{});
        bool 宿主完成=false;
        if(回.阶段==重构_首轮阶段::待结算与渠道 && 回.结构.状态==重构_结构结论::停门 &&
           回.根差幅 && 回.定位.打开 && 回.核收 && 回.核收->结果状态==基础数据::结论::已核收 &&
           (回.定位.打开->已核收 || (回.引导前 && 回.承接后 &&
            回.引导前->结果状态==基础数据::结论::保存已确认 && 回.承接后->结果状态==基础数据::结论::保存已确认))){
            auto 信号=安装程序停止信号();
            if(信号.成功())宿主完成=宿->运行隔离网页(信号.租约->停止请求);
        }
        auto& 结束=宿->关闭();
        记录启动返回(L"隔离装配收尾",[&](auto& 文){
            auto 结=[](const auto& 项){return 项 ? static_cast<int>(项->结果状态) : -1;};
            文<<L"PID="<<GetCurrentProcessId()<<L" 定位="<<static_cast<int>(回.定位.状态)
              <<L" 位置="<<回.定位.阶段<<L" 系统="<<回.定位.系统错误
              <<L" 打开="<<结(回.定位.打开)<<L" 重开="<<(回.定位.打开 && 回.定位.打开->已核收)
              <<L" 阶段="<<static_cast<int>(回.阶段)<<L" 行="<<回.拒绝行
              <<L" 结构="<<static_cast<int>(回.结构.状态)<<L" 步骤="<<static_cast<int>(回.结构.步骤)
              <<L" 读回原因="<<(回.结构.读回原因 ? static_cast<int>(*回.结构.读回原因) : -1)
              <<L" 底座="<<结(回.结构.底座)<<L" 种子="<<回.种子文件数<<L" 规则="<<回.规则数
              <<L" 组织="<<回.组织数<<L" 句型="<<回.句型数<<L" 零槽="<<回.零槽组数
              <<L" 声明="<<回.声明数<<L" 新发表="<<回.发表声明数<<L" 关系="<<回.关系定义数
              <<L" 引导前="<<结(回.引导前)<<L" 核收="<<结(回.核收)<<L" 承接后="<<结(回.承接后)
              <<L" 学习记录="<<回.学习记录数<<L" 学习需求="<<回.学习需求数
              <<L" 已核双根差幅="<<回.根差幅.has_value()
              <<L" 网页正常退出="<<宿主完成<<L" 调度保存="<<结(结束.调度保存)<<L" 当前成员="<<回.任务成员数<<L" 关闭="<<结(结束.关库)<<L" 释放="<<结束.已释放定位;
            if(结束.调度){
                const auto& 账=*结束.调度;
                文<<L" 轮="<<账.最后阶段<<L" 后继="<<账.后继阶段<<L" 末次="<<static_cast<int>(账.末次.状态)
                  <<L" 本轮原件="<<账.本轮原件<<L" 核同="<<账.本轮核同<<L" 完善交接="<<账.完善交接.size();
                if(账.来话核收)文<<L" 来话="<<static_cast<int>(账.来话核收->状态)<<L" 来话步骤="<<static_cast<int>(账.来话核收->步骤);
                if(!账.完善交接.empty()){
                    const auto& 件=账.完善交接.back();
                    auto 阶=[](const auto& 项){return 项 ? int(项->状态) : -1;};
                    文<<L" 首迁="<<阶(件.首迁)<<L" 候选="<<阶(件.候选交接)<<L" 因素="<<阶(件.因素交接)
                      <<L" 检查="<<阶(件.检查迁移)<<L" 实例="<<阶(件.实例交接)<<L" 条件="<<阶(件.条件交接)<<L" 待执="<<阶(件.待执迁移)
                <<L" 询问动作="<<(件.执行 && 件.执行->动作!=基础数据::稳定码{})
                <<L" 已建表达="<<(件.执行 && 件.执行->表达!=基础数据::稳定码{})
                <<L" 许可="<<件.许可.has_value()<<L" 进入="<<阶(件.进入迁移)<<L" 结束="<<阶(件.结束迁移)
                <<L" 评估="<<阶(件.评估迁移)<<L" 待答="<<阶(件.本问等待)<<L" 表达首迁="<<阶(件.表达首迁)
                <<L" 表达进入="<<阶(件.表达进入)<<L" 出站="<<阶(件.输出)
                <<L" 出站底座="<<(件.输出 && 件.输出->底座 ? int(件.输出->底座->结果状态) : -1)<<L" 队列回执="<<(件.输出 && 件.输出->信息.has_value());
            if(件.条件交接){
                const auto& 条=*件.条件交接;
                文<<L" 条件步骤="<<int(条.步骤);
                if(条.底座)文<<L" 条件底座="<<int(条.底座->结果状态)<<L" 失败阶段="<<int(条.底座->失败阶段)
                    <<L" 位置="<<(条.底座->位置 ? std::to_wstring(*条.底座->位置) : L"-");
            }
                    if(件.实例交接)文<<L" 实例步骤="<<int(件.实例交接->步骤)<<L" 实例位数="<<件.实例交接->位置.size();
                    if(件.检查迁移)文<<L" 后态="<<(件.检查迁移->后 ? 件.检查迁移->后->状态值 : -1);
                }
                if(!账.本轮语言.empty() && 账.本轮语言.back()){
                    const auto& 句=*账.本轮语言.back();
                    文<<L" 答后复核="<<账.本轮答后.size()<<L" 答义="<<句.答义.has_value()
                      <<L" 答源="<<(句.原问!=基础数据::稳定码{} && 句.原表达!=基础数据::稳定码{} &&
                                      句.输出!=基础数据::稳定码{} && 句.实发!=基础数据::稳定码{})
                      <<L" 分流="<<static_cast<int>(句.分流)<<L" 语句="<<static_cast<int>(句.状态)
                      <<L" 解析="<<(句.解析!=基础数据::稳定码{})<<L" 采用="<<(句.采用!=基础数据::稳定码{})<<L" 需求="<<(句.需求!=基础数据::稳定码{});
                }
            }
        });
        if(回.阶段==重构_首轮阶段::待结算与渠道 && 回.结构.状态==重构_结构结论::停门 &&
           宿主完成 && 结束.调度保存 && !结束.调度收尾失败 && 结束.关库 && 结束.关库->结果状态==基础数据::结论::已关闭 && 结束.已释放定位)
            return {选项.模式,程序运行状态::已完成,程序失败阶段::无};
    }catch(...){return 停止;}
    return 停止;
#else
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
        auto 定位 = 取得自动定位(选项.验证同窗需求主体, 地址输出, 租约, 阶段);
        请求.意图 = 定位.重开 ? 数据集打开意图::重开 : 数据集打开意图::首建;
        请求.绝对目录 = std::move(定位.绝对目录);
        请求.预期标识 = 定位.预期标识;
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
#endif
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

// 新库装配与原定位共用同一租约。
namespace 海中鱼巣 {
const 重构_停门关闭& 重构_停门装配::关闭() noexcept {
    if (!已关_) {
        已关_ = true;
        停止管理段();
        if (已开_) 关闭结果_.关库 = 库_.关闭({});
        try { 关闭结果_.已释放定位 = 关闭定位(租约_); }
        catch (...) { 关闭结果_.已释放定位 = false; }
    }
    return 关闭结果_;
}

重构_装配回执 重构_停门装配::定位并绑定(const 普通应用配置& 配置) noexcept {
    using 判 = 重构_装配结论;
    重构_装配回执 回;
    if (已用_ || 已关_) { 回.状态 = 判::重复调用; return 回; }
    已用_ = true;
    auto 拒 = [&](判 结) noexcept {
        回.状态 = 结;
        关闭();
        return std::move(回);
    };
    try {
        if (!重构_核首轮配置(配置)) return 拒(判::配置拒绝);
        配置_.emplace(配置);
        auto 地址 = 网页地址输出::仅浏览器;
#ifdef HY_EGO_ISOLATED_ASSEMBLY
        // 项目所有者的单次部署请求必须指名本轮独占根，不是业务放行开关。
        const auto 请求=取进程项(L"HY_EGO_PUBLISH_WEB_POLICY_V1");
        const auto 隔离根=取进程项(L"HY_EGO_ISOLATED_ROOT");
        if(请求 && (!隔离根 || 隔离根->empty() || *请求!=L"ARCH-L3-01/20270101-2021/v1@"+*隔离根))
            return 拒(判::配置拒绝);
        受理隔离规则发布_=请求.has_value();
#endif
        auto 定位 = 取得自动定位(true, 地址, 租约_, 回.阶段,受理隔离规则发布_);
        回.阶段 = L"受控路径";
        if (地址 != 网页地址输出::仅浏览器 || 定位.绝对目录.empty() || 定位.绝对目录.size() > INT_MAX)
            return 拒(判::路径无效);
        const auto 转换 = [&](char* 输出, int 长) {
            return WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, 定位.绝对目录.data(),
                static_cast<int>(定位.绝对目录.size()), 输出, 长, nullptr, nullptr);
        };
        const int 长 = 转换(nullptr, 0);
        if (长 <= 0) return 拒(判::路径无效);
        std::string 路径(static_cast<size_t>(长), '\0');
        if (转换(路径.data(), 长) != 长) return 拒(判::路径无效);
        回.阶段 = L"打开及核原库";
        const auto 用途 = 定位.重开 ? 基础数据::意图::重开 : 基础数据::意图::首建;
        回.打开 = 库_.打开({std::move(路径), 用途, 定位.预期标识});
        const auto& 开 = *回.打开;
        if (开.结果状态 != 基础数据::结论::已打开) return 拒(判::打开失败);
        已开_ = true;
        if (开.原库 != 定位.预期标识 || 开.用途 != 用途 || 开.已核收 != 定位.重开
            || 开.入口根.has_value() != 定位.重开 || (开.入口根 && *开.入口根 == 基础数据::稳定码{}))
            return 拒(判::库不符);
        配置_->重开已核收库 = 开.已核收;
        const auto 式 = 开.已核收 ? 重构_引导方式::原库重开 : 重构_引导方式::受控首建;
        auto& 型 = 概念_.特征概念();
        回.阶段 = L"特征值";
        auto 值 = 值_.初始化(式);
        if (值.状态 != 重构_特征值结论::就绪) { 回.结构 = std::move(值); return 拒(判::结构失败); }
        回.阶段 = L"四本体";
        auto 根 = 概念_.初始化(式);
        if (!根.根组) { 回.结构 = std::move(根); return 拒(判::结构失败); }
        回.阶段 = L"特征概念";
        auto 型根 = 型.初始化(式);
        if (型根.状态 != 重构_概念结论::就绪) { 回.结构 = std::move(型根); return 拒(判::结构失败); }
        auto 核 = [&](const wchar_t* 项, 重构_结构回执 据) {
            回.阶段 = 项;
            if (据.状态 == 重构_结构结论::就绪) return true;
            回.结构 = std::move(据);
            return false;
        };
        if (!核(L"存在引用", 概念_.初始化存在引用(式)) || !核(L"存在", 存在_.初始化(式))
            || !核(L"组成", 存在_.初始化组成(式))) return 拒(判::结构失败);
        回.阶段 = L"系统场景";
        auto 场 = 场景_.系统引导(式);
        if (!场.登记) { 回.结构 = std::move(场); return 拒(判::结构失败); }
        if (!核(L"成员", 场景_.初始化成员结构(式)) || !核(L"特征", 特征_.初始化(式))
            || !核(L"实例与归组", 特征_.初始化实例全域(式)) || !核(L"状态", 状态_.初始化(式))
            || !核(L"类型声明", 型.初始化声明(值_, 式)) || !核(L"二次定义", 型.初始化二次定义(式))
            || !核(L"存在集合", 型.初始化存在集合(存在_, 式)) || !核(L"消息快照", 型.初始化消息快照(式))
            || !核(L"窗口消息", 消息_.初始化(库_, 式))) return 拒(判::结构失败);
        if (!开.已核收) {
            回.阶段 = L"引导外设";
            auto 外设 = 场景_.按需引导(场.登记->外设);
            if (!外设.信息) { 回.结构 = std::move(外设); return 拒(判::结构失败); }
        }
        回.阶段 = L"四世界同根";
        回.入口 = 重构_核验入口根(库_, 定位.预期标识, 开, 概念_, 场景_, 重构_入口范围::含外设);
        if (!回.入口->信息) return 拒(判::入口失败);
        回.状态 = 判::停门已绑定;
        return 回;
    } catch (const std::bad_alloc&) { return 拒(判::资源不足); }
    catch (const std::system_error& e) { 回.系统错误 = e.code().value(); return 拒(判::定位失败); }
    catch (...) { return 拒(判::内部错误); }
}
}
