#include "新_基础数据集.介质.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <winioctl.h>
#include <bcrypt.h>
#include <algorithm>
#include <filesystem>
#include <limits>
#include <utility>

namespace 海中鱼巣::基础数据 {
namespace {
using 路径 = std::filesystem::path;
constexpr std::uint32_t 段限 = 1u << 30;
constexpr std::uint32_t 帧限 = 128u << 20;
constexpr DWORD 直写 = FILE_FLAG_WRITE_THROUGH | FILE_FLAG_OPEN_REPARSE_POINT;
struct 句柄 {
    HANDLE 值 = INVALID_HANDLE_VALUE;
    句柄() = default;
    explicit 句柄(HANDLE 句) noexcept : 值(句) {}
    ~句柄() { if (值 != INVALID_HANDLE_VALUE) CloseHandle(值); }
    句柄(const 句柄&) = delete;
    句柄& operator=(const 句柄&) = delete;
    句柄(句柄&& 原) noexcept : 值(std::exchange(原.值, INVALID_HANDLE_VALUE)) {}
    句柄& operator=(句柄&& 原) noexcept { std::swap(值, 原.值); return *this; }
};

std::wstring 完整名(HANDLE 句) {
    constexpr DWORD 标志 = VOLUME_NAME_GUID | FILE_NAME_NORMALIZED;
    auto 长 = GetFinalPathNameByHandleW(句, nullptr, 0, 标志);
    if (!长) throw 结论::保存故障;
    std::wstring 路(长, L'\0');
    auto 实 = GetFinalPathNameByHandleW(句, 路.data(), 长, 标志);
    if (!实 || 实 >= 长) throw 结论::保存故障;
    路.resize(实);
    return 路;
}
void 核文件(HANDLE 句, bool 目录, const 路径& 名) {
    auto 实际名 = 完整名(句);
    if (CompareStringOrdinal(名.c_str(), -1, 实际名.c_str(), -1, TRUE) != CSTR_EQUAL)
        throw 结论::恢复证据冲突;
    BY_HANDLE_FILE_INFORMATION 信息{};
    if (!GetFileInformationByHandle(句, &信息) || (信息.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
        || (!!(信息.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 目录)
        || (!目录 && (信息.nNumberOfLinks != 1 || GetFileType(句) != FILE_TYPE_DISK)))
        throw 结论::恢复证据冲突;
}
句柄 取文件(const 路径& 名, DWORD 权, DWORD 共享, DWORD 方式, DWORD 选项) {
    句柄 句(CreateFileW(名.c_str(), 权, 共享, nullptr, 方式, 选项, nullptr));
    if (句.值 == INVALID_HANDLE_VALUE) {
        auto 错 = GetLastError();
        if (错 == ERROR_SHARING_VIOLATION || 错 == ERROR_ALREADY_EXISTS || 错 == ERROR_FILE_EXISTS)
            throw 结论::已占用;
        if (错 == ERROR_FILE_NOT_FOUND || 错 == ERROR_PATH_NOT_FOUND) throw 结论::材料不完整;
        throw 结论::保存故障;
    }
    核文件(句.值, (选项 & FILE_FLAG_BACKUP_SEMANTICS) != 0, 名);
    return 句;
}
void 定址(HANDLE 句, std::uint32_t 偏移) {
    LARGE_INTEGER 位{};
    位.QuadPart = 偏移;
    if (!SetFilePointerEx(句, 位, nullptr, FILE_BEGIN)) throw 结论::保存故障;
}
void 写足(HANDLE 句, 字节段 源) {
    while (!源.empty()) {
        DWORD 实{};
        if (!WriteFile(句, 源.data(), static_cast<DWORD>(源.size()), &实, nullptr) || !实 || 实 > 源.size())
            throw 结论::保存故障;
        源 = 源.subspan(实);
    }
}
字节串 读足(const 路径& 名, std::uint32_t 偏移, std::uint32_t 长度) {
    auto 句 = 取文件(名, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT);
    LARGE_INTEGER 大小{};
    if (!GetFileSizeEx(句.值, &大小) || 大小.QuadPart <= 0 || 大小.QuadPart > 段限) throw 结论::材料不完整;
    if (!长度) 长度 = static_cast<std::uint32_t>(大小.QuadPart);
    if (长度 > 帧限 || 长度 > 大小.QuadPart || 偏移 > 大小.QuadPart - 长度) throw 结论::材料不完整;
    定址(句.值, 偏移);
    字节串 返回(长度);
    for (DWORD 已读 = 0; 已读 < 长度;) {
        DWORD 实{};
        if (!ReadFile(句.值, 返回.data() + 已读, 长度 - 已读, &实, nullptr) || !实) throw 结论::材料不完整;
        已读 += 实;
    }
    return 返回;
}

路径 核卷(const 路径& 根) {
    句柄 根目录(CreateFileW(根.c_str(), FILE_READ_ATTRIBUTES | FILE_TRAVERSE,
        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (根目录.值 == INVALID_HANDLE_VALUE) throw 结论::保存故障;
    auto 绝对根 = 完整名(根目录.值);
    if (!绝对根.starts_with(L"\\\\?\\Volume{") || !绝对根.ends_with(L"}\\")) throw 结论::入口非法;
    wchar_t 文件系统[64]{};
    if (GetDriveTypeW(根.c_str()) != DRIVE_FIXED ||
        !GetVolumeInformationByHandleW(根目录.值, nullptr, 0, nullptr, nullptr, nullptr, 文件系统, 64) ||
        wcscmp(文件系统, L"NTFS") != 0) throw 结论::格式不支持;
    // 宿主仍须核实目标设备的元数据保证。设备未说明刷新能力时停门。
    auto 卷名 = 绝对根.substr(0, 绝对根.size()-1);
    句柄 卷(CreateFileW(卷名.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr));
    STORAGE_PROPERTY_QUERY 问{};
    问.PropertyId = StorageDeviceWriteCacheProperty;
    问.QueryType = PropertyStandardQuery;
    STORAGE_WRITE_CACHE_PROPERTY 答{};
    DWORD 实{};
    if (卷.值 == INVALID_HANDLE_VALUE ||
        !DeviceIoControl(卷.值, IOCTL_STORAGE_QUERY_PROPERTY, &问, sizeof(问), &答, sizeof(答), &实, nullptr)
        || 实 < sizeof(答) || 答.Size < sizeof(答) ||
        (答.WriteCacheEnabled != WriteCacheDisabled && !(答.WriteCacheEnabled == WriteCacheEnabled &&
            答.FlushCacheSupported && 答.WriteThroughSupported == WriteThroughSupported)))
        throw 结论::保存故障;
    return 路径(绝对根);
}

路径 段名(const 路径& 根, 文件族 族, const 稳定码& 段) {
    字节串 序;
    编码器::编码写出(序, 段);
    std::wstring 名 = L"HYDS-P1-" + std::to_wstring(static_cast<unsigned>(族)) + L"-";
    for (auto 字 : 序) {
        名.push_back(L"0123456789abcdef"[字 >> 4]);
        名.push_back(L"0123456789abcdef"[字 & 15]);
    }
    if (名.size() > 250) throw 结论::资源失败;
    return 根 / 名;
}

字节串 包帧(const 库标识& 库, const 帧位& 位, 字节段 内容) {
    if (内容.size() > 帧限) throw 结论::资源失败;
    字节串 帧{'H','Y','D','S','-','P','1',static_cast<std::uint8_t>(位.族)};
    帧.reserve(内容.size() + 160);
    帧.insert(帧.end(), 库.begin(), 库.end());
    编码器::编码写出(帧, 位.段);
    编码器::编码写出(帧, 位.偏移);
    编码器::编码写出(帧, 位.组);
    编码器::编码写出(帧, 位.帧序);
    编码器::编码写出(帧, 内容.size());
    帧.insert(帧.end(), 内容.begin(), 内容.end());
    编码器::编码写出(帧, 内容.size());
    编码器::编码写出(帧, 位.帧序);
    auto 和 = 介质::摘要(帧);
    帧.insert(帧.end(), 和.begin(), 和.end());
    if (帧.size() > 帧限) throw 结论::资源失败;
    return 帧;
}
字节串 解帧(const 库标识& 库, const 帧位& 位, const 字节串& 缓) {
    constexpr std::string_view 格式 = "HYDS-P1";
    if (缓.size() < 56 || !std::equal(格式.begin(), 格式.end(), 缓.begin()) ||
        缓[7] != static_cast<unsigned>(位.族)) throw 结论::格式不支持;
    if (!std::equal(库.begin(), 库.end(), 缓.begin()+8)) throw 结论::库身份不符;
    auto 段 = 字节段(缓).first(缓.size()-32);
    const auto 和 = 介质::摘要(段);
    if (!std::equal(和.begin(), 和.end(), 缓.end()-32) || (位.族 != 文件族::生效 && 和 != 位.校验))
        throw 结论::恢复证据冲突;
    段 = 段.subspan(24);
    if (编码器::编码读入(段) != 位.段 || 编码器::编码读入计数(段) != 位.偏移 ||
        编码器::编码读入(段) != 位.组 || 编码器::编码读入(段) != 位.帧序) throw 结论::恢复证据冲突;
    const auto 长 = 编码器::编码读入计数(段);
    if (长 > 段.size()) throw 结论::材料不完整;
    auto 内容 = 段.first(长);
    段 = 段.subspan(长);
    if (编码器::编码读入计数(段) != 长 || 编码器::编码读入(段) != 位.帧序 || !段.empty())
        throw 结论::恢复证据冲突;
    return {内容.begin(), 内容.end()};
}
帧位 槽位(unsigned 槽, unsigned 副本) {
    if (槽 > 1 || 副本 > 1) throw 结论::内部不一致;
    return {文件族::生效, 编码器::扩展界({}, 槽*2+副本+1)};
}
}

struct 介质::会话 {
    路径 根;
    库标识 库{};
    std::vector<句柄> 目录;
    句柄 租约;
    struct 流 {
        句柄 打开;
        稳定码 段;
        std::uint32_t 末{};
        bool 脏{};
    };
    std::array<流, 4> 文件流;
};

介质::介质() : 文件(std::make_unique<会话>()) {}
介质::~介质() = default;

void 介质::写定位(字节串& 出, const 帧位& 位) {
    出.push_back(static_cast<std::uint8_t>(位.族));
    if (位.族 == 文件族{}) return;
    编码器::编码写出(出, 位.段);
    编码器::编码写出(出, 位.组);
    编码器::编码写出(出, 位.帧序);
    编码器::编码写出(出, 位.偏移);
    编码器::编码写出(出, 位.长度);
    出.insert(出.end(), 位.校验.begin(), 位.校验.end());
}
帧位 介质::读定位(字节段& 段) {
    if (段.empty()) throw 结论::材料不完整;
    帧位 位{};
    位.族 = static_cast<文件族>(段.front());
    段 = 段.subspan(1);
    if (位.族 == 文件族{}) return 位;
    if (位.族 > 文件族::清单) throw 结论::格式不支持;
    位.段 = 编码器::编码读入(段);
    位.组 = 编码器::编码读入(段);
    位.帧序 = 编码器::编码读入(段);
    const auto 起 = 编码器::编码读入计数(段), 长 = 编码器::编码读入计数(段);
    if (!长 || 长 > 帧限 || 起 > 段限 - 长 || 位.段 == 稳定码{} || 段.size() < 位.校验.size())
        throw 结论::材料不完整;
    位.偏移 = static_cast<std::uint32_t>(起);
    位.长度 = static_cast<std::uint32_t>(长);
    std::copy_n(段.begin(), 位.校验.size(), 位.校验.begin());
    段 = 段.subspan(位.校验.size());
    return 位;
}

校验值 介质::摘要(字节段 内容) {
    校验值 校验{};
    if (内容.size() > MAXDWORD) throw 结论::资源失败;
    // CNG 的同步接口只读输入，签名仍使用 PUCHAR。
    if (BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0, const_cast<PUCHAR>(内容.data()),
        static_cast<ULONG>(内容.size()), 校验.data(), static_cast<ULONG>(校验.size())) < 0)
        throw 结论::保存故障;
    return 校验;
}

void 介质::领取独占(const 打开请求& 请求) {
    auto& 库 = *文件;
    if (请求.预期库 == 库标识{} || 请求.受控路径.empty() ||
        请求.受控路径.find('\0') != std::string::npos) throw 结论::入口非法;
    auto 宽 = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, 请求.受控路径.c_str(), -1, nullptr, 0);
    if (!宽) throw 结论::入口非法;
    std::wstring 名(宽, L'\0');
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, 请求.受控路径.c_str(), -1, 名.data(), 宽))
        throw 结论::入口非法;
    名.pop_back();
    库.根 = 路径(名).make_preferred();
    库.库 = 请求.预期库;
    if (!库.根.is_absolute() || 库.根.root_name().native().size() != 2 || !库.根.has_filename() ||
        库.根.root_name().native()[1] != L':') throw 结论::入口非法;
    auto 当前 = 核卷(库.根.root_path());
    const auto 相对 = 库.根.relative_path();
    库.根 = 当前 / 相对;
    const bool 首建 = 请求.用途 == 意图::首建;
    for (const auto& 级 : 相对) {
        if (级.empty() || 级 == L"." || 级 == L".." || 级.native().find(L':') != std::wstring::npos ||
            级.native().back() == L'.' || 级.native().back() == L' ') throw 结论::入口非法;
        当前 /= 级;
        if (当前 == 库.根 && 首建 && !CreateDirectoryW(当前.c_str(), nullptr))
            throw GetLastError() == ERROR_ALREADY_EXISTS ? 结论::已占用 : 结论::保存故障;
        库.目录.push_back(取文件(当前, FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE,
            OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT));
    }
    库.租约 = 取文件(库.根 / L"HYDS-P1.lock", GENERIC_READ | GENERIC_WRITE, 0,
        首建 ? CREATE_NEW : OPEN_EXISTING, 直写);
    if (首建) {
        写足(库.租约.值, 库.库);
        if (!FlushFileBuffers(库.租约.值)) throw 结论::保存故障;
        for (unsigned 槽 = 0; 槽 < 2; ++槽) for (unsigned 副 = 0; 副 < 2; ++副) {
            auto 位 = 槽位(槽, 副);
            auto 新 = 取文件(段名(库.根, 位.族, 位.段), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, CREATE_NEW, 直写);
            写足(新.值, 包帧(库.库, 位, {}));
            if (!FlushFileBuffers(新.值) || !读完整帧(槽, 副).empty()) throw 结论::保存故障;
        }
    }
    定址(库.租约.值, 0);
    库标识 读回{};
    DWORD 实{};
    if (!ReadFile(库.租约.值, 读回.data(), 16, &实, nullptr) || 实 != 16 || 读回 != 库.库) throw 结论::库身份不符;
}

字节串 介质::读完整帧(const 帧位& 位) const {
    if (位.段 == 稳定码{} || !位.长度 || 位.族 < 文件族::页 || 位.族 > 文件族::清单)
        throw 结论::恢复证据冲突;
    return 解帧(文件->库, 位, 读足(段名(文件->根, 位.族, 位.段), 位.偏移, 位.长度));
}
字节串 介质::读完整帧(unsigned 槽, unsigned 副本) const {
    auto 位 = 槽位(槽, 副本);
    return 解帧(文件->库, 位, 读足(段名(文件->根, 位.族, 位.段), 0, 0));
}

帧位 介质::写完整帧(文件族 族, const 稳定码& 组, const 稳定码& 序, 字节段 内容) {
    if (族 < 文件族::页 || 族 > 文件族::清单) throw 结论::内部不一致;
    auto& 流 = 文件->文件流[static_cast<unsigned>(族)-1];
    for (;;) {
        if (流.打开.值 == INVALID_HANDLE_VALUE) {
            // 重开不续写旧段。独占目录内只申请尚未使用的段名，不打开旧尾作写入。
            do {
                流.段 = 编码器::扩展界(流.段, 1);
                auto 名 = 段名(文件->根, 族, 流.段);
                句柄 新(CreateFileW(名.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ,
                    nullptr, CREATE_NEW, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
                if (新.值 != INVALID_HANDLE_VALUE) {
                    核文件(新.值, false, 名);
                    流.打开 = std::move(新);
                    break;
                }
                if (GetLastError() != ERROR_FILE_EXISTS) throw 结论::保存故障;
            } while (true);
            流.末 = 0;
        }
        帧位 位{族, 流.段, 组, 序, 流.末};
        auto 帧 = 包帧(文件->库, 位, 内容);
        if (帧.size() > 段限 - 流.末) {
            刷新并核实();
            流.打开 = 句柄{};
            continue;
        }
        位.长度 = static_cast<std::uint32_t>(帧.size());
        std::copy(帧.end()-32, 帧.end(), 位.校验.begin());
        写足(流.打开.值, 帧);
        流.末 += 位.长度;
        流.脏 = true;
        return 位;
    }
}
void 介质::写完整帧(unsigned 槽, unsigned 副本, 字节段 内容) {
    const auto 位 = 槽位(槽, 副本);
    auto 帧 = 包帧(文件->库, 位, 内容);
    auto 句 = 取文件(段名(文件->根, 位.族, 位.段), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, OPEN_EXISTING, 直写);
    try {
        写足(句.值, 帧);
        if (!SetEndOfFile(句.值) || !FlushFileBuffers(句.值)) throw 结论::提交未定;
        auto 回 = 读完整帧(槽, 副本);
        if (!std::equal(回.begin(), 回.end(), 内容.begin(), 内容.end())) throw 结论::提交未定;
    } catch (...) { throw 结论::提交未定; }
}
void 介质::刷新并核实() {
    for (auto& 流 : 文件->文件流) if (流.脏) {
        LARGE_INTEGER 大小{};
        if (!FlushFileBuffers(流.打开.值) || !GetFileSizeEx(流.打开.值, &大小) || 大小.QuadPart != 流.末)
            throw 结论::保存故障;
        流.脏 = false;
    }
}
}
