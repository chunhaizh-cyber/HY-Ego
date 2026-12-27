#include "基础数据集.持久存储.h"

#include <algorithm>
#include <limits>
#include <optional>
#include <string_view>
#include <system_error>
#include <utility>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>

namespace 海中鱼巣::持久存储 {
namespace {

[[noreturn]] void 失败(const char* 操作, DWORD 错误 = GetLastError()) {
    throw std::system_error(static_cast<int>(错误), std::system_category(), 操作);
}

void 核验状态(NTSTATUS 状态, const char* 操作) {
    if (状态 < 0) 失败(操作, static_cast<DWORD>(状态));
}

struct 摘要句柄 final {
    BCRYPT_ALG_HANDLE 算法{};
    BCRYPT_HASH_HANDLE 哈希{};
    ~摘要句柄() {
        if (哈希) BCryptDestroyHash(哈希);
        if (算法) BCryptCloseAlgorithmProvider(算法, 0);
    }
};

class 文件句柄 final {
public:
    explicit 文件句柄(HANDLE 值) : 值_(值) {
        if (值_ == INVALID_HANDLE_VALUE) 失败("打开持久文件或目录");
    }
    ~文件句柄() {
        if (值_ != INVALID_HANDLE_VALUE) CloseHandle(值_);
    }
    文件句柄(const 文件句柄&) = delete;
    文件句柄& operator=(const 文件句柄&) = delete;
    文件句柄(文件句柄&& 其他) noexcept
        : 值_(std::exchange(其他.值_, INVALID_HANDLE_VALUE)) {}
    HANDLE 取() const noexcept { return 值_; }
    void 关闭() {
        if (值_ != INVALID_HANDLE_VALUE && !CloseHandle(std::exchange(值_, INVALID_HANDLE_VALUE)))
            失败("关闭持久文件或目录");
    }
private:
    HANDLE 值_;
};

std::wstring 十六进制(const 文件标识& 标识) {
    constexpr wchar_t 表[] = L"0123456789abcdef";
    std::wstring 结果;
    结果.reserve(2 * 标识.size());
    for (auto 字节 : 标识) {
        结果 += 表[字节 >> 4];
        结果 += 表[字节 & 15];
    }
    return 结果;
}

bool 合法数据名(std::wstring_view 名, bool 只许增量 = false) {
    if (名.starts_with(L"delta-")) 名.remove_prefix(6);
    else if (!只许增量 && 名.starts_with(L"snapshot-")) 名.remove_prefix(9);
    else return false;
    return 名.size() == 32 && 名.find_first_not_of(L"0123456789abcdef") == 名.npos;
}

std::wstring 实际路径(HANDLE 句柄) {
    constexpr DWORD 标志 = VOLUME_NAME_GUID | FILE_NAME_NORMALIZED;
    const auto 长度 = GetFinalPathNameByHandleW(句柄, nullptr, 0, 标志);
    if (!长度) 失败("查询持久路径长度");
    std::wstring 路径(长度, L'\0');
    const auto 已取 = GetFinalPathNameByHandleW(句柄, 路径.data(), 长度, 标志);
    if (!已取) 失败("核对持久路径");
    if (已取 >= 长度) 失败("持久路径已变化", ERROR_INVALID_NAME);
    路径.resize(已取);
    return 路径;
}

void 核验对象(HANDLE 句柄, const std::wstring& 路径, bool 是目录) {
    BY_HANDLE_FILE_INFORMATION 信息{};
    if (!GetFileInformationByHandle(句柄, &信息)) 失败("读取持久文件属性");
    if (GetFileType(句柄) != FILE_TYPE_DISK || (信息.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
        || ((信息.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) != 是目录
        || (!是目录 && 信息.nNumberOfLinks != 1))
        失败("拒绝非普通对象、重解析点或文件链接", ERROR_ACCESS_DENIED);
    const auto 实际 = 实际路径(句柄);
    if (CompareStringOrdinal(实际.c_str(), -1, 路径.c_str(), -1, TRUE) != CSTR_EQUAL)
        失败("持久路径与授权位置不符", ERROR_BAD_PATHNAME);
}

文件句柄 打开文件(const std::wstring& 路径, DWORD 访问, DWORD 方式) {
    const DWORD 标志 = FILE_FLAG_OPEN_REPARSE_POINT
        | ((访问 & GENERIC_WRITE) ? FILE_FLAG_WRITE_THROUGH : 0);
    文件句柄 文件(CreateFileW(路径.c_str(), 访问, 0, nullptr, 方式, 标志, nullptr));
    核验对象(文件.取(), 路径, false);
    return 文件;
}

文件句柄 打开目录(const std::wstring& 路径) {
    return 文件句柄(CreateFileW(路径.c_str(), FILE_READ_ATTRIBUTES | FILE_TRAVERSE,
        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
}

// 只接受盘符绝对路径。先固定盘根对应的卷，后续只使用该卷的规范路径。
std::wstring 固定卷根(std::wstring& 路径) {
    std::replace(路径.begin(), 路径.end(), L'/', L'\\');
    if (!路径.empty() && 路径.back() == L'\\') 路径.pop_back();
    if (路径.size() < 4 || 路径.size() > 32000 || 路径[1] != L':' || 路径[2] != L'\\'
        || !((路径[0] >= L'A' && 路径[0] <= L'Z') || (路径[0] >= L'a' && 路径[0] <= L'z')))
        失败("持久目录须为本地盘符绝对路径", ERROR_BAD_PATHNAME);
    for (std::size_t i = 3; i < 路径.size(); ++i) {
        const auto 字 = 路径[i];
        if (字 < 32 || std::wstring_view(L"<>:\"|?*").find(字) != std::wstring_view::npos
            || (字 == L'\\' && 路径[i - 1] == L'\\')
            || ((字 == L'.' || 字 == L' ') && (i + 1 == 路径.size() || 路径[i + 1] == L'\\')))
            失败("持久目录包含非法路径分量", ERROR_BAD_PATHNAME);
    }
    if (路径.back() == L'\\') 失败("持久目录包含空分量", ERROR_BAD_PATHNAME);
    const auto 盘根 = 路径.substr(0, 3);
    if (GetDriveTypeW(盘根.c_str()) != DRIVE_FIXED) 失败("持久目录须位于固定磁盘", ERROR_NOT_SUPPORTED);
    auto 根 = 打开目录(盘根);
    auto 卷根 = 实际路径(根.取());
    if (!卷根.starts_with(L"\\\\?\\Volume{") || !卷根.ends_with(L"}\\"))
        失败("拒绝映射盘或非本地卷", ERROR_BAD_PATHNAME);
    wchar_t 文件系统[32]{};
    if (!GetVolumeInformationByHandleW(根.取(), nullptr, 0, nullptr, nullptr, nullptr, 文件系统, 32))
        失败("读取持久卷文件系统");
    if (std::wstring_view(文件系统) != L"NTFS") 失败("持久卷须为 NTFS", ERROR_NOT_SUPPORTED);
    根.关闭();
    return 卷根;
}

void 核空目录(const std::wstring& 目录, bool 已持租约) {
    WIN32_FIND_DATAW 项{};
    const auto 通配 = 目录 + L"*";
    const auto 查找 = FindFirstFileW(通配.c_str(), &项);
    if (查找 == INVALID_HANDLE_VALUE) {
        const auto 错误 = GetLastError();
        if (错误 == ERROR_FILE_NOT_FOUND && !已持租约) return;
        失败("核对首建目录", 错误);
    }
    bool 非空 = false, 有锁 = false;
    do {
        const std::wstring_view 名(项.cFileName);
        if (名 == L"." || 名 == L"..") continue;
        if (已持租约 && 名 == L"LOCK") 有锁 = true;
        else { 非空 = true; break; }
    } while (FindNextFileW(查找, &项));
    const auto 错误 = GetLastError();
    if (!FindClose(查找)) 失败("结束首建目录核对");
    if (非空) 失败("首建目录非空", ERROR_DIR_NOT_EMPTY);
    if (错误 != ERROR_NO_MORE_FILES) 失败("枚举首建目录", 错误);
    if (已持租约 && !有锁) 失败("首建租约缺失", ERROR_INVALID_DATA);
}

std::uint64_t 文件长度(HANDLE 文件) {
    LARGE_INTEGER 长度{};
    if (!GetFileSizeEx(文件, &长度)) 失败("读取持久文件长度");
    if (长度.QuadPart < 0) 失败("持久文件长度无效", ERROR_INVALID_DATA);
    return static_cast<std::uint64_t>(长度.QuadPart);
}

DWORD 分块(std::size_t 剩余) noexcept {
    return static_cast<DWORD>((std::min<std::size_t>)(剩余, 1024 * 1024));
}

void 写入并核收(文件句柄& 文件, std::uint64_t 起点, std::span<const std::uint8_t> 内容) {
    constexpr auto 上界 = static_cast<std::uint64_t>((std::numeric_limits<LONGLONG>::max)());
    if (起点 > 上界 || 内容.size() > 上界 - 起点) 失败("持久写入超界", ERROR_FILE_TOO_LARGE);
    const auto 终点 = 起点 + 内容.size();
    while (!内容.empty()) {
        DWORD 已写{};
        if (!WriteFile(文件.取(), 内容.data(), 分块(内容.size()), &已写, nullptr)) 失败("写入持久文件");
        if (!已写 || 已写 > 内容.size()) 失败("持久写入字节数异常", ERROR_WRITE_FAULT);
        内容 = 内容.subspan(已写);
    }
    if (!FlushFileBuffers(文件.取())) 失败("刷新持久文件");
    if (文件长度(文件.取()) != 终点) 失败("持久写入终点不符", ERROR_WRITE_FAULT);
    文件.关闭();
}

} // namespace

摘要值 摘要(std::span<const std::uint8_t> 内容) {
    摘要句柄 计算;
    核验状态(BCryptOpenAlgorithmProvider(&计算.算法, BCRYPT_SHA256_ALGORITHM, nullptr, 0), "打开 SHA-256");
    核验状态(BCryptCreateHash(计算.算法, &计算.哈希, nullptr, 0, nullptr, 0, 0), "建立 SHA-256 计算");
    while (!内容.empty()) {
        const auto 数量 = 分块(内容.size());
        核验状态(BCryptHashData(计算.哈希, const_cast<PUCHAR>(内容.data()), 数量, 0), "更新 SHA-256");
        内容 = 内容.subspan(数量);
    }
    摘要值 结果{};
    核验状态(BCryptFinishHash(计算.哈希, 结果.data(), static_cast<ULONG>(结果.size()), 0), "完成 SHA-256");
    return 结果;
}

文件标识 新标识() {
    文件标识 结果{};
    核验状态(BCryptGenRandom(nullptr, 结果.data(), static_cast<ULONG>(结果.size()),
        BCRYPT_USE_SYSTEM_PREFERRED_RNG), "生成持久文件标识");
    if (std::all_of(结果.begin(), 结果.end(), [](auto 值) { return 值 == 0; }))
        失败("随机标识无效", ERROR_INVALID_DATA);
    return 结果;
}

std::wstring 文件名(bool 快照, const 文件标识& 标识) {
    return (快照 ? L"snapshot-" : L"delta-") + 十六进制(标识);
}

struct 目录租约::资源 final {
    std::wstring 前缀;
    std::vector<文件句柄> 目录组;
    std::optional<文件句柄> 独占;
};

目录租约::目录租约(const std::wstring& 绝对路径, bool 首建)
    : 资源_(std::make_unique<资源>()) {
    auto 路径 = 绝对路径;
    auto& 前缀 = 资源_->前缀;
    前缀 = 固定卷根(路径);
    // 分量逐一打开，拒绝重解析。存续期间保留各级句柄，不共享删除权限。
    for (std::size_t 起点 = 3; 起点 < 路径.size();) {
        const auto 分隔 = 路径.find(L'\\', 起点);
        前缀.append(路径, 起点, 分隔 - 起点);
        if (首建 && 分隔 == 路径.npos && !CreateDirectoryW(前缀.c_str(), nullptr)) {
            const auto 错误 = GetLastError();
            if (错误 != ERROR_ALREADY_EXISTS) 失败("建立持久目录", 错误);
        }
        auto& 当前 = 资源_->目录组.emplace_back(打开目录(前缀));
        核验对象(当前.取(), 前缀, true);
        前缀 += L'\\';
        if (分隔 == 路径.npos) break;
        起点 = 分隔 + 1;
    }
    if (首建) 核空目录(前缀, false);
    资源_->独占.emplace(打开文件(前缀 + L"LOCK", GENERIC_READ | GENERIC_WRITE,
        首建 ? CREATE_NEW : OPEN_EXISTING));
    if (首建) {
        if (!FlushFileBuffers(资源_->独占->取())) 失败("刷新首建租约");
        核空目录(前缀, true);
    }
}

目录租约::~目录租约() = default;

const std::wstring& 目录租约::目录() const {
    if (!资源_) 失败("持久目录租约已关闭", ERROR_INVALID_HANDLE);
    return 资源_->前缀;
}

字节组 目录租约::读取(const std::wstring& 名, std::uint64_t 最大字节, bool* 有尾部) {
    if (名 != L"CURRENT" && !合法数据名(名)) 失败("非法持久读取文件名", ERROR_INVALID_NAME);
    auto 文件 = 打开文件(目录() + 名, GENERIC_READ, OPEN_EXISTING);
    const auto 大小 = 文件长度(文件.取());
    if (有尾部 && 大小 < 最大字节) 失败("持久文件缺少已提交字节", ERROR_HANDLE_EOF);
    const auto 读取量 = 有尾部 ? 最大字节 : 大小;
    字节组 结果;
    if (读取量 > 最大字节 || 读取量 > 结果.max_size()) 失败("持久文件超过读取上界", ERROR_FILE_TOO_LARGE);
    结果.resize(static_cast<std::size_t>(读取量));
    std::span<std::uint8_t> 剩余(结果);
    while (!剩余.empty()) {
        DWORD 已读{};
        if (!ReadFile(文件.取(), 剩余.data(), 分块(剩余.size()), &已读, nullptr)) 失败("读取持久文件");
        if (!已读 || 已读 > 剩余.size()) 失败("持久文件短读", ERROR_HANDLE_EOF);
        剩余 = 剩余.subspan(已读);
    }
    if (文件长度(文件.取()) != 大小) 失败("持久文件读取期间长度变化", ERROR_INVALID_DATA);
    if (有尾部) *有尾部 = 大小 != 读取量;
    文件.关闭();
    return 结果;
}

std::uint64_t 目录租约::长度(const std::wstring& 名) {
    if (名 != L"CURRENT" && !合法数据名(名)) 失败("非法持久长度查询文件名", ERROR_INVALID_NAME);
    auto 文件 = 打开文件(目录() + 名, GENERIC_READ, OPEN_EXISTING);
    const auto 大小 = 文件长度(文件.取());
    文件.关闭();
    return 大小;
}

void 目录租约::新建(const std::wstring& 名, std::span<const std::uint8_t> 内容) {
    if (!合法数据名(名)) 失败("非法持久新建文件名", ERROR_INVALID_NAME);
    auto 文件 = 打开文件(目录() + 名, GENERIC_READ | GENERIC_WRITE, CREATE_NEW);
    写入并核收(文件, 0, 内容);
}

void 目录租约::追加(const std::wstring& 名, std::uint64_t 预期长度,
    std::span<const std::uint8_t> 内容) {
    if (!合法数据名(名, true)) 失败("非法持久增量文件名", ERROR_INVALID_NAME);
    auto 文件 = 打开文件(目录() + 名, GENERIC_READ | GENERIC_WRITE, OPEN_EXISTING);
    if (文件长度(文件.取()) != 预期长度) 失败("持久增量长度冲突", ERROR_INVALID_DATA);
    LARGE_INTEGER 位置{};
    位置.QuadPart = static_cast<LONGLONG>(预期长度);
    if (!SetFilePointerEx(文件.取(), 位置, nullptr, FILE_BEGIN)) 失败("定位持久增量");
    写入并核收(文件, 预期长度, 内容);
}

void 目录租约::发布头(std::span<const std::uint8_t> 内容, bool 首建, bool& 可能已切换) {
    可能已切换 = false;
    if (内容.empty()) 失败("拒绝发布空存储头", ERROR_INVALID_DATA);
    const auto 生效 = 目录() + L"CURRENT";
    if (!首建) {
        auto 旧头 = 打开文件(生效, GENERIC_READ, OPEN_EXISTING);
        旧头.关闭();
    }
    const auto 临时 = 目录() + L"pending-" + 十六进制(新标识());
    auto 新头 = 打开文件(临时, GENERIC_READ | GENERIC_WRITE, CREATE_NEW);
    写入并核收(新头, 0, 内容);

    // 不允许跨卷复制、先删旧头或失败后搜索候选。进入改名后任何异常都须独立核实。
    const DWORD 标志 = MOVEFILE_WRITE_THROUGH | (首建 ? 0 : MOVEFILE_REPLACE_EXISTING);
    可能已切换 = true;
    if (!MoveFileExW(临时.c_str(), 生效.c_str(), 标志)) 失败("切换持久存储头");
    const auto 回读 = 读取(L"CURRENT", 内容.size());
    if (!std::equal(回读.begin(), 回读.end(), 内容.begin(), 内容.end()))
        失败("持久存储头独立读回不符", ERROR_INVALID_DATA);
}

void 目录租约::关闭() {
    auto 当前 = std::move(资源_);
    if (!当前) return;
    当前->独占->关闭();
    for (auto 项 = 当前->目录组.rbegin(); 项 != 当前->目录组.rend(); ++项) 项->关闭();
}

} // namespace 海中鱼巣::持久存储
