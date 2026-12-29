#pragma once

#include "新_基础数据集.编码.h"
#include "新_基础数据集.介质.h"
#include <atomic>
#include <mutex>
#include <deque>
#include <map>
#include <set>
#include <shared_mutex>

namespace 海中鱼巣::基础数据 {
enum class 索引 : std::uint8_t { 主表, 所属, 目标, 入向, 键消费, 源边, 目标边, 自键, 等值 };
struct 值首 {
    std::uint8_t 型{};
    std::uint64_t 长{};
    std::array<std::uint8_t, 32> 首段{};
    auto operator<=>(const 值首&) const = default;
    bool 需原件() const noexcept { return 长 > (型 == 4 ? 首段.size() : 首段.size() / 8); }
};
struct 键位 {
    索引 表{};
    稳定码 首, 次, 码;
    // 原始表不分配值首。物理相同只用于页内父界核对，等值索引排序另带所读根。
    std::shared_ptr<const 值首> 值界;
    bool operator==(const 键位& 乙) const {
        return 表 == 乙.表 && 首 == 乙.首 && 次 == 乙.次 && 码 == 乙.码 &&
            (值界 == 乙.值界 || (值界 && 乙.值界 && *值界 == *乙.值界));
    }
    std::strong_ordering operator<=>(const 键位& 乙) const {
        if (值界 || 乙.值界) throw 结论::内部不一致;
        if (auto 比 = 表 <=> 乙.表; 比 != 0) return 比;
        if (auto 比 = 首 <=> 乙.首; 比 != 0) return 比;
        if (auto 比 = 次 <=> 乙.次; 比 != 0) return 比;
        return 码 <=> 乙.码;
    }
};
struct 前缀 {
    索引 表{};
    稳定码 首, 次;
    auto operator<=>(const 前缀&) const = default;
};
using 原件 = std::shared_ptr<const 记录>;
struct 改动 {
    原件 旧, 新;
    bool 启用等值索引{};
    std::optional<bool> 字段键声明; // 仅该次准备中使用，重放从原根与同组声明推导。
};
struct 页槽;
using 页引 = std::shared_ptr<页槽>;
struct 树根 { 页引 顶; 稳定码 序; 页引 值顶; };
using 根引 = std::shared_ptr<const 树根>;
struct 页额 {
    // 已经轮到的重办写者只能使用本数据集的驻留页。仅限本线程该次准备，
    // 不传递任何输入、根、权限或业务状态，冷读/扩容由退队后的原入口办理。
    struct 需另备 {};
    inline static thread_local const 页额* 限驻留{};
    static constexpr std::size_t 页字节 = 16384;
    std::atomic_uint64_t 已用{}, 待落页量{};
    std::uint64_t 限额{};
    std::mutex 队门;
    std::deque<std::weak_ptr<页槽>> 冷队, 热队;
    介质* 盘{};
    // 只在独占打开的单次全根核验中存在，运行期始终为空。
    std::optional<介质::页核读> 恢复读口;
};
struct 页项 { 键位 键; 原件 值; 页引 子; bool 启用等值索引{}; };
struct 页 {
    std::vector<页项> 项;
    std::shared_ptr<页额> 预算;
    std::uint64_t 占额{}, 续帧{};
    ~页();
};

using 固定页 = std::shared_ptr<const 页>;
struct 页槽 {
    std::mutex 装载门;
    std::shared_ptr<页额> 预算;
    固定页 驻留;
    std::weak_ptr<const 页> 在途;
    帧位 地址;
    稳定码 替换序; // 旧检查点晚于换根写出此页时，按真正替换它的组登记。
    // 按独立的待落逻辑页及其溢出量计压，同一槽被多根共享只计一次。
    std::uint64_t 待落{};
    ~页槽() { if (待落) 预算->待落页量.fetch_sub(待落); }
    bool 再访{};
};

// 内部迭代位置从不离开一次调用。父路径承接换叶，避开旧根叶链。
struct 预算耗尽 {};
struct 用量 {
    // 同根、同线程、单次遍历内复用段句柄，不共享文件位置或跨调用留用。
    介质::页核读 读口;
    bool 可撤比对{}; // 恢复优化额外固定的页可让位给原单根核验。
    std::uint64_t 页数{}, 上限{UINT64_MAX};
    void 取(std::uint64_t 数 = 1);
};
struct 遍历 {
    std::vector<std::pair<固定页, std::size_t>> 路;
    用量* 计{};
    const 根引* 值根{};
    const 直接值* 查值{};
    const 页项* 下项(const 页引& 顶, const 键位& 起, bool 跳过起);
};
struct 取项器;
class 页树 final {
    friend class 发布器;
    friend class 存储器;
    friend struct 取项器;
    mutable std::shared_mutex 门;
    根引 当前 = std::make_shared<树根>();
    std::shared_ptr<页额> 预算;
public:
    explicit 页树(std::uint64_t 字节);
    根引 固定当前根() const;
    static 固定页 定位页(const 页引& 槽, 用量* 计 = nullptr, const 键位* 父界 = nullptr);
    根引 定位页(const 帧位& 地址, const 稳定码& 序, const 帧位& 值址 = {}) const;
    static bool 有序键(const 根引& 根, const 稳定码& 码, 用量* 计 = nullptr);
    static void 核值索引(const 根引& 根, const 稳定码& 应有值项);
    static 原件 定位页(const 根引& 根, const 稳定码& 码, 用量* 页数 = nullptr);
    static std::vector<键位> 记录键(const 记录& 项);
    static void 扫描范围(const 读取项& 项);
    static void 流式核对(const 记录& 项);
    static bool 流式核对(const 根引& 根, const 集合要求& 约, std::set<前缀>& 依赖);
    static 读取结果 扫描范围(const 根引& 根, const 读取请求& 输入);
    static 核对结果 流式核对(const 根引& 根, const 核对请求& 输入, std::set<前缀>* 依赖 = nullptr);
    static bool 流式核对(const 根引& 根, const 稳定码& 已删);
    根引 构造变化页(const 根引& 根, std::span<const 改动> 增量, std::vector<页引>* 退出 = nullptr) const;
    std::optional<帧位> 构造变化页(const 根引& 根, std::size_t 限页, 帧位* 值址 = nullptr) const;
    static void 回收页(根引& 旧根) noexcept;
    void 回收页(std::vector<页引>& 已退出, const 稳定码& 替换序) const;
};
}
