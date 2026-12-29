// 文件规则：日志系统只做人读诊断、运行观察、调试定位和审计辅助；不得承载机器事实或修复结构。
#pragma once

#if defined(HY_EGO_DEBUG_LOG_MANAGER_REPLY) || defined(HY_EGO_DEBUG_LOG_L1_COST)
#include <atomic>
#endif
#include <chrono>
#include <cstdint>
#include <cwchar>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <limits>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>

#include "开关.调试切片.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

namespace 海中鱼巣 {

enum class 日志类别 {
    逻辑错误,
    运行,
    调试,
    事件
};

enum class 事件类别 : std::uint32_t {
    未知 = 0,
    节点结构 = 1,
    主信息结构 = 2,
    关系结构 = 3,
    索引结构 = 4,
    领域结构 = 5
};

enum class 事件写入结果 : std::uint32_t {
    未确认 = 0,
    已确认写入 = 1,
    入口拒绝 = 2,
    业务失败 = 3
};

struct 事件材料 {
    std::wstring 入口名称;
    事件类别 类别 = 事件类别::未知;
    事件写入结果 写入结果 = 事件写入结果::未确认;
    std::uint64_t 仓库编号 = 0;
    std::uint64_t 节点编号 = 0;
    std::uint64_t 节点版本 = 0;
    std::uint64_t 主信息编号 = 0;
    std::uint64_t 主信息版本 = 0;
    std::uint64_t 关系编号 = 0;
    std::uint64_t 关系版本 = 0;
    std::uint64_t 索引键 = 0;
    std::uint64_t 结构事件顺序号 = 0;
    std::uint64_t 结构事件时间戳 = 0;
    std::wstring 摘要;
};

inline std::filesystem::path 日志目录路径() {
    return L"D:\\海中鱼巣\\日志";
}

inline bool 调试日志切片名可用(std::wstring_view 切片名) {
    if (切片名.empty()) {
        return false;
    }
    for (const wchar_t 字符 : 切片名) {
        if (字符 == L'\\' || 字符 == L'/' || 字符 == L':' || 字符 == L'*'
            || 字符 == L'?' || 字符 == L'"' || 字符 == L'<' || 字符 == L'>'
            || 字符 == L'|' || 字符 == L'.') {
            return false;
        }
    }
    return true;
}

inline std::filesystem::path 日志文件路径(日志类别 类别, std::wstring_view 调试切片名 = {}) {
    switch (类别) {
    case 日志类别::逻辑错误:
        return 日志目录路径() / L"逻辑错误.log";
    case 日志类别::运行:
        return 日志目录路径() / L"运行.log";
    case 日志类别::事件:
        return 日志目录路径() / L"事件.log";
    case 日志类别::调试:
        if (!调试日志切片名可用(调试切片名)) {
            return {};
        }
        return 日志目录路径() / (std::wstring(L"调试_") + std::wstring(调试切片名) + L".log");
    }
    return {};
}

inline std::wstring 当前日志时间文本() {
    const auto 当前时间点 = std::chrono::system_clock::now();
    const std::time_t 当前时间 = std::chrono::system_clock::to_time_t(当前时间点);
    std::tm 本地时间{};
    localtime_s(&本地时间, &当前时间);

    wchar_t 时间文本[32]{};
    std::wcsftime(时间文本, 32, L"%Y-%m-%d %H:%M:%S", &本地时间);
    return 时间文本;
}

inline const wchar_t* 日志类别文本(日志类别 类别) {
    switch (类别) {
    case 日志类别::逻辑错误:
        return L"逻辑错误";
    case 日志类别::运行:
        return L"运行";
    case 日志类别::调试:
        return L"调试";
    case 日志类别::事件:
        return L"事件";
    }
    return L"未知";
}

inline const wchar_t* 事件类别文本(事件类别 类别) {
    switch (类别) {
    case 事件类别::节点结构:
        return L"节点结构";
    case 事件类别::主信息结构:
        return L"主信息结构";
    case 事件类别::关系结构:
        return L"关系结构";
    case 事件类别::索引结构:
        return L"索引结构";
    case 事件类别::领域结构:
        return L"领域结构";
    case 事件类别::未知:
        return L"未知";
    }
    return L"未知";
}

inline const wchar_t* 事件写入结果文本(事件写入结果 结果) {
    switch (结果) {
    case 事件写入结果::已确认写入:
        return L"已确认写入";
    case 事件写入结果::入口拒绝:
        return L"入口拒绝";
    case 事件写入结果::业务失败:
        return L"业务失败";
    case 事件写入结果::未确认:
        return L"未确认";
    }
    return L"未确认";
}

inline bool 事件类别有效(事件类别 类别) {
    return 类别 == 事件类别::节点结构
        || 类别 == 事件类别::主信息结构
        || 类别 == 事件类别::关系结构
        || 类别 == 事件类别::索引结构
        || 类别 == 事件类别::领域结构;
}

inline bool 事件写入结果有效(事件写入结果 结果) {
    return 结果 == 事件写入结果::已确认写入
        || 结果 == 事件写入结果::入口拒绝
        || 结果 == 事件写入结果::业务失败;
}

inline bool 事件材料含结构材料(const 事件材料& 材料) {
    return 材料.仓库编号 != 0
        || 材料.节点编号 != 0
        || 材料.主信息编号 != 0
        || 材料.关系编号 != 0
        || 材料.索引键 != 0;
}

inline bool 事件材料是否可写入(const 事件材料& 材料) {
    return !材料.入口名称.empty()
        && 事件类别有效(材料.类别)
        && 事件写入结果有效(材料.写入结果)
        && 事件材料含结构材料(材料);
}

inline std::string 转为UTF8(std::wstring_view 文本) {
    if (文本.empty() || 文本.size() > static_cast<std::size_t>((std::numeric_limits<int>::max)())) {
        return {};
    }

    const int 输入长度 = static_cast<int>(文本.size());
    const int 输出长度 = WideCharToMultiByte(CP_UTF8, 0, 文本.data(), 输入长度, nullptr, 0, nullptr, nullptr);
    if (输出长度 <= 0) {
        return {};
    }

    std::string 结果(static_cast<std::size_t>(输出长度), '\0');
    WideCharToMultiByte(CP_UTF8, 0, 文本.data(), 输入长度, 结果.data(), 输出长度, nullptr, nullptr);
    return 结果;
}

namespace 日志系统内部 {
inline bool 写入日志实现(日志类别 类别, std::wstring_view 模块, std::wstring_view 入口, std::wstring_view 内容, std::wstring_view 调试切片名) {
    if (内容.empty()) {
        return false;
    }

#ifdef HY_EGO_DEBUG_LOG_L1_COST
    // 实例收工后经统一入口一次交付，固定全部既有目录，拒绝重解析及覆盖。
    if (类别 == 日志类别::调试 && 调试切片名 == L"L1_COST") {
        wchar_t 号[100]{};
        const auto 长 = GetEnvironmentVariableW(L"HY_L1_RUN", 号, 100);
        if (!长 || 长 >= 100 || 模块 != L"新_基础数据集" || 入口 != L"内部性能") return false;
        std::wstring_view 标识(号, 长);
        if (!标识.ends_with(L"-s5-diag") ||
            标识.find_first_not_of(L"0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-_") != 标识.npos)
            return false;
        struct 固定 {
            HANDLE 句 = INVALID_HANDLE_VALUE;
            ~固定() { if (句 != INVALID_HANDLE_VALUE) CloseHandle(句); }
        };
        固定 目录[4], 输出;
        std::filesystem::path 路 = L"D:\\";
        unsigned 序{};
        const wchar_t* 层[] = { L"TEMP", L"海中鱼巣", L"DATA-L1-01", 号 };
        for (auto 名 : 层) {
            路 /= 名;
            auto& 句 = 目录[序++].句;
            句 = CreateFileW(路.c_str(), FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE,
                nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
            BY_HANDLE_FILE_INFORMATION 信息{};
            if (句 == INVALID_HANDLE_VALUE || !GetFileInformationByHandle(句, &信息) ||
                !(信息.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || (信息.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT))
                return false;
        }
        static std::atomic_uint64_t 次{};
        路 /= L"调试_L1_COST-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
            std::to_wstring(次.fetch_add(1, std::memory_order_relaxed)) + L".log";
        auto 字节 = 转为UTF8(内容);
        if (字节.empty() || 字节.size() > 32u * 1024 * 1024) return false;
        输出.句 = CreateFileW(路.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
            FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
        DWORD 实{};
        return 输出.句 != INVALID_HANDLE_VALUE &&
            WriteFile(输出.句, 字节.data(), static_cast<DWORD>(字节.size()), &实, nullptr) && 实 == 字节.size();
    }
#endif
    const auto 文件路径 = 日志文件路径(类别, 调试切片名);
    if (文件路径.empty()) {
        return false;
    }

    std::error_code 错误码;
    std::filesystem::create_directories(文件路径.parent_path(), 错误码);
    if (错误码) {
        return false;
    }

    std::wostringstream 日志内容;
    日志内容 << L"[" << 当前日志时间文本() << L"]"
        << L" 类别=" << 日志类别文本(类别)
        << L" 模块=" << 模块
        << L" 入口=" << 入口
        << L'\n'
        << 内容 << L"\n\n";

    const std::string UTF8内容 = 转为UTF8(日志内容.str());
    if (UTF8内容.empty()) {
        return false;
    }

    // 序列化同一进程的整条追加，防止长记录分段刷新时与其他线程交错。
    static std::mutex 追加互斥;
    std::lock_guard 锁(追加互斥);
    std::ofstream 日志(文件路径, std::ios::app | std::ios::binary);
    if (!日志.is_open()) {
        return false;
    }

    日志 << UTF8内容;
    日志.close();
    return 日志.good();
}
} // namespace 日志系统内部

// 非调试类别的公开写入口；调试类别只能经 调试日志<调试切片::名>(...)（见 核心/开关.调试切片.h）。
inline bool 写入日志(日志类别 类别, std::wstring_view 模块, std::wstring_view 入口, std::wstring_view 内容) {
    if (类别 == 日志类别::调试) return false;
    return 日志系统内部::写入日志实现(类别, 模块, 入口, 内容, {});
}

inline bool 记录逻辑错误日志(std::wstring_view 模块, std::wstring_view 入口, std::wstring_view 内容) {
    return 写入日志(日志类别::逻辑错误, 模块, 入口, 内容);
}

inline bool 记录运行日志(std::wstring_view 模块, std::wstring_view 入口, std::wstring_view 内容) {
    return 写入日志(日志类别::运行, 模块, 入口, 内容);
}


// 同一线程的嵌套调用共用一条时间线。业务锁内只取点，最外层离开后才格式化。
namespace 调试内部 {
class 筹办计时 final {
    using 钟 = std::chrono::steady_clock;
    struct 点 { const wchar_t* 名; std::uint64_t 号; 钟::time_point 时刻; };
    struct 时间线 {
        点 项[128];
        unsigned 数 = 0;
        bool 截断 = false;
        bool 关注 = false;
        std::uint64_t 落盘次数 = 0;
        钟::duration 落盘{};
    };
    inline static thread_local 时间线* 当前 = nullptr;
    static 时间线& 本线程() noexcept { static thread_local 时间线 表{}; return 表; }
    static auto 微秒(钟::duration d) noexcept {
        return std::chrono::duration_cast<std::chrono::microseconds>(d).count();
    }
    const bool 首层;
    const std::uint64_t 编号;
public:
    筹办计时(const wchar_t* 名, std::uint64_t 号, bool 关注 = false) noexcept
        : 首层(!当前), 编号(号) {
        if constexpr (!调试切片信息<调试切片::TASK_TIMELINE>::开启) return;
        if (首层) {
            当前 = &本线程();
            当前->数 = 0;
            当前->截断 = 当前->关注 = false;
            当前->落盘次数 = 0;
            当前->落盘 = {};
        }
        当前->关注 |= 关注;
        记(名);
    }
    筹办计时(const 筹办计时&) = delete;
    筹办计时& operator=(const 筹办计时&) = delete;
    void 记(const wchar_t* 名) const noexcept {
        if constexpr (!调试切片信息<调试切片::TASK_TIMELINE>::开启) return;
        if (当前->数 < 128) 当前->项[当前->数++] = {名, 编号, 钟::now()};
        else 当前->截断 = true;
    }
    class 落盘计时 final {
        时间线* const 表 = 当前;
        const 钟::time_point 起 = 表 ? 钟::now() : 钟::time_point{};
    public:
        ~落盘计时() noexcept {
            if (表) { ++表->落盘次数; 表->落盘 += 钟::now() - 起; }
        }
    };
    ~筹办计时() noexcept {
        if constexpr (!调试切片信息<调试切片::TASK_TIMELINE>::开启) return;
        记(L"返回");
        if (!首层) return;
        const auto& 表 = *当前;
        当前 = nullptr;
        const auto 起 = 表.项[0].时刻;
        const auto 总 = 微秒(钟::now() - 起);
        if (!表.关注 && 总 < 50000) return;
        try {
            std::wostringstream 文;
            文 << L"T=" << 编号 << L" 起点微秒=" << 微秒(起.time_since_epoch())
               << L" 总微秒=" << 总 << L" 提交头次数=" << 表.落盘次数
               << L" 提交头微秒=" << 微秒(表.落盘) << L" 截断=" << 表.截断;
            for (unsigned i = 0; i < 表.数; ++i) {
                const auto& p = 表.项[i];
                文 << L" " << p.名 << L"@" << p.号 << L"+" << 微秒(p.时刻 - 起);
            }
            (void)记录运行日志(L"任务", L"筹办函数计时", 文.str());
        } catch (...) { /* 只隔离诊断格式化和输出异常。 */ }
    }
};
}

inline bool 记录事件日志(std::wstring_view 模块, std::wstring_view 入口, std::wstring_view 内容) {
    return 写入日志(日志类别::事件, 模块, 入口, 内容);
}

inline bool 记录结构事件日志(const 事件材料& 材料) {
    if (!事件材料是否可写入(材料)) {
        return false;
    }

    std::wostringstream 内容;
    内容 << L"事件类别=" << 事件类别文本(材料.类别)
        << L"\n写入结果=" << 事件写入结果文本(材料.写入结果)
        << L"\n仓库编号=" << 材料.仓库编号
        << L"\n节点编号=" << 材料.节点编号
        << L"\n节点版本=" << 材料.节点版本
        << L"\n主信息编号=" << 材料.主信息编号
        << L"\n主信息版本=" << 材料.主信息版本
        << L"\n关系编号=" << 材料.关系编号
        << L"\n关系版本=" << 材料.关系版本
        << L"\n索引键=" << 材料.索引键
        << L"\n结构事件顺序号=" << 材料.结构事件顺序号
        << L"\n结构事件时间戳=" << 材料.结构事件时间戳
        << L"\n摘要=" << 材料.摘要;
    return 记录事件日志(L"结构事件", 材料.入口名称, 内容.str());
}

template <调试切片 切片, class 内容型>
bool 调试日志(std::wstring_view 模块, std::wstring_view 入口, 内容型&& 内容);

// 调试日志的唯一写入口：私有，只对 调试日志<切片> 开放，不能绕过切片开关直接调用。
class 调试日志写入口 final {
    static bool 写(std::wstring_view 切片名, std::wstring_view 模块, std::wstring_view 入口, std::wstring_view 内容) {
        return 日志系统内部::写入日志实现(日志类别::调试, 模块, 入口, 内容, 切片名);
    }
    template <调试切片 切片, class 内容型>
    friend bool 调试日志(std::wstring_view 模块, std::wstring_view 入口, 内容型&& 内容);
};

// 统一调试日志入口。切片未开启时整段在编译期丢弃；内容可传文本，或传返回文本的可调用对象
// （只在切片开启时求值，避免关闭时仍拼接字符串）。
template <调试切片 切片, class 内容型>
bool 调试日志(std::wstring_view 模块, std::wstring_view 入口, 内容型&& 内容) {
    if constexpr (调试切片信息<切片>::开启) {
        if constexpr (std::is_invocable_v<内容型&>) {
            const std::wstring 文本(内容());
            return 调试日志写入口::写(调试切片信息<切片>::名称, 模块, 入口, 文本);
        } else {
            return 调试日志写入口::写(调试切片信息<切片>::名称, 模块, 入口, std::wstring_view(内容));
        }
    } else {
        (void)模块; (void)入口; (void)内容;
        return false;
    }
}

#ifdef HY_EGO_DEBUG_LOG_FUNCTION_TIMING
// 本线程每个具名点只登记一次。计时期间不分配、不加锁、不写日志。
namespace 日志系统内部::函数计时 {
using 时钟 = std::chrono::steady_clock;
struct 统计;
inline thread_local 统计* 首项 = nullptr;
struct 统计 final {
    const wchar_t* 名;
    统计* 下项;
    std::uint64_t 次数{};
    时钟::duration 累计{}, 自身{}, 取锁{};
    explicit 统计(const wchar_t* 名称) noexcept : 名(名称), 下项(首项) { 首项 = this; }
};
struct 作用域;
inline thread_local 作用域* 当前 = nullptr;
struct 作用域 final {
    统计& 项;
    作用域* 父;
    时钟::time_point 起;
    时钟::duration 子调用{};
    explicit 作用域(统计& 记录) noexcept : 项(记录), 父(当前), 起(时钟::now()) { 当前 = this; }
    作用域(const 作用域&) = delete;
    作用域& operator=(const 作用域&) = delete;
    void 已取锁() noexcept { 项.取锁 += 时钟::now() - 起; }
    ~作用域() noexcept {
        const auto 总 = 时钟::now() - 起;
        当前 = 父;
        if (父) 父->子调用 += 总;
        ++项.次数;
        项.累计 += 总;
        项.自身 += 总 - 子调用;
    }
};
// 只在批次边界输出本线程已结束调用的累计值。自身仍包括未布点的下游及等待。
inline void 汇报(const wchar_t* 阶段, std::size_t 序号 = 0) noexcept {
    try {
        const auto 微秒 = [](时钟::duration t) { return std::chrono::duration_cast<std::chrono::microseconds>(t).count(); };
        std::wostringstream 文本;
        文本 << L"线程=" << GetCurrentThreadId() << L" 批次=" << 序号
             << L" UTC毫秒=" << std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch()).count()
             << L" 函数 次数 累计微秒 自身微秒 取锁微秒";
        for (auto* p = 首项; p; p = p->下项) {
            文本 << L'\n' << p->名 << L' ' << p->次数 << L' ' << 微秒(p->累计)
                 << L' ' << 微秒(p->自身) << L' ' << 微秒(p->取锁);
        }
        (void)调试日志<调试切片::FUNCTION_TIMING>(L"函数计时", 阶段, 文本.str());
    } catch (...) {}
}
}
#define HY_EGO_TIME_FUNCTION(名称) \
    static thread_local ::海中鱼巣::日志系统内部::函数计时::统计 本函数统计{名称}; \
    ::海中鱼巣::日志系统内部::函数计时::作用域 本次函数计时{本函数统计}
#else
#define HY_EGO_TIME_FUNCTION(名称) ((void)0)
#endif

#if defined(HY_EGO_DEBUG_LOG_LEARNING_HANDOFF) || defined(HY_EGO_DEBUG_LOG_MANAGER_REPLY)

// 仅用于一次条件检查到模拟学习接收的跨线程计时。所有时间均取自同一进程的单调时钟。
// 锁等待为本线程在任务互斥的条件变量上累计的争用时长，不代表其余时间全是计算。
namespace 日志系统内部 {
namespace 学习交接计时 {
using 时钟 = std::chrono::steady_clock;
inline thread_local 时钟::duration 任务锁等待{};
inline thread_local std::uint64_t 等待次数{};
struct 争用计时 {
    bool 争用;
    时钟::time_point 起点;
    explicit 争用计时(bool 忙) noexcept : 争用(忙), 起点(忙 ? 时钟::now() : 时钟::time_point{}) {}
    ~争用计时() noexcept {
        if (争用) {
            任务锁等待 += 时钟::now() - 起点;
            ++等待次数;
        }
    }
};

#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
// 只在同步调用栈上传递本次 W/T。异步交接从消费方已持有的请求重建。
struct 定位;
inline thread_local const 定位* 当前 = nullptr;
struct 定位 {
    const 定位* 上层 = 当前;
    std::uint64_t 工作, 任务;
    explicit 定位(std::uint64_t W, std::uint64_t T) noexcept : 工作(W), 任务(T) { 当前 = this; }
    ~定位() noexcept { 当前 = 上层; }
    定位(const 定位&) = delete;
    定位& operator=(const 定位&) = delete;
};

struct 时点 {
    const wchar_t* 阶段 = nullptr;
    std::uint64_t 方法 = 0;
    时钟::time_point 时间{};
    时钟::duration 等待{};
    std::uint64_t 次数 = 0;
    void 取(const wchar_t* 名, std::uint64_t M = 0) noexcept {
        if (!当前 || !当前->工作) return;
        时间 = 时钟::now();
        等待 = 任务锁等待;
        次数 = 等待次数;
        阶段 = 名;
        方法 = M;
    }
    // 锁内只取时点，局部变量先于业务锁声明，析构时已解锁。
    ~时点() noexcept {
        if (!阶段 || !当前) return;
        try {
            using namespace std::chrono;
            (void)调试日志<调试切片::LEARNING_HANDOFF>(L"筹办学习", 阶段, [&] {
                std::wostringstream 文;
                文 << L"PID=" << ::GetCurrentProcessId() << L" tid=" << ::GetCurrentThreadId()
                   << L" W=" << 当前->工作 << L" T=" << 当前->任务 << L" M=" << 方法
                   << L" us=" << duration_cast<microseconds>(时间.time_since_epoch()).count()
                   << L" wait_us=" << duration_cast<microseconds>(等待).count() << L" waits=" << 次数;
                return 文.str();
            });
        } catch (...) {} // 诊断失败不能改变工作、发布和回执。
    }
};
inline void 记(const wchar_t* 名, std::uint64_t M = 0) noexcept {
    时点 点;
    点.取(名, M);
}
#endif
} // namespace 学习交接计时
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
inline std::atomic<unsigned> 工作执行数{};
struct 工作执行计数 {
    工作执行计数() noexcept { 工作执行数.fetch_add(1, std::memory_order_relaxed); }
    ~工作执行计数() noexcept { 工作执行数.fetch_sub(1, std::memory_order_relaxed); }
};
#endif
} // namespace 日志系统内部
#endif
}

#ifdef HY_EGO_DEBUG_LOG_MIN_LOOP
#define 海中鱼巣记录最小闭环调试日志(模块, 入口, 内容) \
    do { \
        (void)::海中鱼巣::调试日志<::海中鱼巣::调试切片::MIN_LOOP>(模块, 入口, 内容); \
    } while (false)
#else
#define 海中鱼巣记录最小闭环调试日志(模块, 入口, 内容) do { } while (false)
#endif
