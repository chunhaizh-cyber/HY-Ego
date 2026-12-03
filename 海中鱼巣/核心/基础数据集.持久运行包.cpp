#include "基础数据集.持久运行包.h"

#include <mutex>

#define NOMINMAX
#include <Windows.h>
#include <bcrypt.h>

#include <algorithm>
#include <array>
#include <limits>
#include <map>
#include <new>
#include <set>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {

using 状态 = 基础持久状态;

struct 提交资格释放 final {
    std::atomic_flag& 占用;
    ~提交资格释放() { 占用.clear(std::memory_order_release); }
};

bool 复用旧编码(const auto& 前组, const auto& 后组, std::uint64_t 原高水位) {
    for (auto it = 后组.begin(); it != 后组.end() && it->first < 原高水位; ++it)
        if (!前组.contains(it->first)) return true;
    return false;
}

void 拷贝权威记录(const auto& 组, auto& 记录) {
    记录.reserve(组.size());
    for (const auto& 项 : 组) 记录.push_back(项.second);
}

} // namespace

struct 基础持久追加候选::内容 final {
    struct 阶段回执 final {
        std::size_t 阶段;
        基础片段发布回执 回执;
    };

    std::shared_ptr<const int> 会话身份, 候选身份;
    基础持久运行包::视图 原视图, 冻结视图;
    std::unique_ptr<基础数据集> 草稿;
    std::size_t 下一阶段 = 0;
    std::set<std::pair<稳定编码, 稳定编码>> 写键;
    std::set<稳定编码> 已换挂子;
    std::vector<阶段回执> 回执组;

    bool 可使用(const std::shared_ptr<const int>& 会话) const noexcept {
        return 会话身份 == 会话 && 草稿 != nullptr;
    }

    void 失效() noexcept {
        草稿.reset();
        冻结视图.reset();
        原视图.reset();
        写键.clear();
        已换挂子.clear();
        回执组.clear();
    }
};

struct 基础候选封存片段::内容 final {
    struct 替换材料 final {
        基础字段关系 旧字段;
        基础字段内容 新内容;
    };

    struct 父边材料 final {
        稳定编码 父;
        std::size_t 子槽;
        std::int64_t 角色;
    };

    std::shared_ptr<const int> 候选身份;
    std::size_t 阶段;
    基础封存追加片段 片段;
    std::vector<std::pair<稳定编码, 稳定编码>> 追加写键;
    std::vector<std::vector<稳定编码>> 初始字段键;
    std::vector<替换材料> 替换组;
    std::vector<父边材料> 父边组;
};

基础持久追加候选::基础持久追加候选() : 内容_(std::make_unique<内容>()) {}
基础持久追加候选::~基础持久追加候选() = default;

基础候选封存片段::基础候选封存片段(std::shared_ptr<const 内容> 材料) noexcept
    : 内容_(std::move(材料)) {}

基础持久运行包::基础持久运行包(std::unique_ptr<基础持久存储> 存储, 视图 初始)
    : 封存身份_(std::make_shared<const int>(0)), 存储_(std::move(存储)), 当前_(std::move(初始)) {}

std::pair<状态, 基础持久运行包::视图> 基础持久运行包::准备(
    std::span<const std::uint8_t> 字节) {
    try {
        auto [解码, 映像] = 解码基础快照(字节);
        if (解码 != 状态::已读取) return {解码, {}};
        if (!映像) return {状态::内部不一致, {}};
        if (!映像->技术材料.empty()) return {状态::格式不支持, {}};

        auto 结构 = std::make_unique<基础数据集>();
        结构->下一个编码_ = 映像->下一个编码;
        for (const auto& 节点 : 映像->节点组)
            结构->节点_.emplace(节点.编码.值, 节点);
        for (auto& 关系 : 映像->外部关系组)
            结构->插入关系已加锁(std::move(关系));
        std::size_t 引用数 = 0;
        for (auto& 字段 : 映像->字段关系组) {
            if (std::holds_alternative<稳定编码>(字段.内容)) ++引用数;
            结构->插入字段已加锁(std::move(字段));
        }
        if (结构->节点_.size() != 映像->节点组.size()
            || 结构->外部关系_.size() != 映像->外部关系组.size()
            || 结构->源关系索引_.size() != 结构->外部关系_.size()
            || 结构->目标关系索引_.size() != 结构->外部关系_.size()
            || 结构->字段关系_.size() != 映像->字段关系组.size()
            || 结构->所属字段索引_.size() != 结构->字段关系_.size()
            || 结构->字段节点索引_.size() != 结构->字段关系_.size()
            || 结构->目标字段索引_.size() != 引用数
            || 结构->入向字段索引_.size() != 引用数) return {状态::内部不一致, {}};

        auto 结果 = std::shared_ptr<基础持久视图>(new 基础持久视图);
        结果->身份_ = 映像->数据集身份;
        结果->下一个编码_ = 映像->下一个编码;
        结果->结构_ = std::move(结构);
        建立自键索引(*结果);
        return {状态::已读取, std::move(结果)};
    } catch (const std::bad_alloc&) {
        return {状态::资源失败, {}};
    } catch (const std::length_error&) {
        return {状态::资源失败, {}};
    } catch (const std::logic_error&) {
        return {状态::内部不一致, {}};
    }
}

std::pair<状态, std::unique_ptr<基础持久运行包>> 基础持久运行包::打开(
    const std::filesystem::path& 目录) {
    try {
        auto [打开状态, 存储] = 基础持久存储::打开(目录);
        if (!存储) return {打开状态, nullptr};
        视图 初始;
        if (打开状态 == 状态::已读取) {
            const auto [读取状态, 字节] = 存储->读取();
            if (读取状态 != 状态::已读取) return {读取状态, nullptr};
            auto [准入状态, 候选] = 准备(字节);
            if (准入状态 != 状态::已读取) return {准入状态, nullptr};
            初始 = std::move(候选);
        } else if (打开状态 != 状态::空仓) {
            return {状态::内部不一致, nullptr};
        }
        return {打开状态, std::unique_ptr<基础持久运行包>(
            new 基础持久运行包(std::move(存储), std::move(初始)))};
    } catch (const std::bad_alloc&) {
        return {状态::资源失败, nullptr};
    }
}

状态 基础持久运行包::校验变更(const 基础持久视图& 前, const 基础持久视图& 后) {
    const auto 原高水位 = 前.下一个编码();
    if (前.数据集身份() != 后.数据集身份() || 后.下一个编码() < 原高水位)
        return 状态::结构冲突;
    const auto& A = 前.结构();
    const auto& B = 后.结构();
    if (复用旧编码(A.节点_, B.节点_, 原高水位)
        || 复用旧编码(A.外部关系_, B.外部关系_, 原高水位)
        || 复用旧编码(A.字段关系_, B.字段关系_, 原高水位)) return 状态::结构冲突;
    if (后.下一个编码() == 原高水位 && A.节点_ == B.节点_
        && A.外部关系_ == B.外部关系_ && A.字段关系_ == B.字段关系_) return 状态::无变化;
    return 状态::已读取;
}

状态 基础持久运行包::提交(const 视图& 预期, const 基础快照映像& 候选) {
    if (提交中_.test_and_set(std::memory_order_acquire)) return 状态::提交占用;
    const 提交资格释放 资格{提交中_};
    if (发布未决_) return 状态::发布结果未知;
    const auto 前 = 读取();
    if (前 != 预期) return 状态::前提已变化;

    const auto [编码, 字节] = 编码基础快照(候选);
    if (编码 != 状态::已读取) return 编码;
    auto [准入, 后] = 准备(字节);
    if (准入 != 状态::已读取) return 准入;
    if (前) {
        const auto 变化 = 校验变更(*前, *后);
        if (变化 != 状态::已读取) return 变化;
    }
    return 发表已准备(std::move(后), 字节);
}

状态 基础持久运行包::发表已准备(视图 后, std::span<const std::uint8_t> 字节, bool 核验未决) {
    auto 提交结果 = 存储_->提交(字节);
    if (核验未决 && 提交结果 == 状态::发布结果未知)
        提交结果 = 存储_->核验未决提交();
    if (提交结果 != 状态::已提交) {
        发布未决_ = 提交结果 == 状态::发布结果未知;
        return 提交结果;
    }
    当前_.exchange(std::move(后), std::memory_order_acq_rel);
    return 状态::已提交;
}

std::vector<基础字段关系> 基础持久视图::查询自键标记(std::string_view 值) const {
    std::vector<基础字段关系> 结果;
    const auto [起点, 终点] = 自键标记_.equal_range(值);
    for (auto it = 起点; it != 终点; ++it) 结果.push_back(*it->second);
    return 结果;
}

namespace {

bool 是精确自键(const 基础字段关系& 字段, 稳定编码 节点, std::string_view 标记) noexcept {
    const auto* 直接值 = std::get_if<基础值>(&字段.内容);
    const auto* 字符串 = 直接值 ? std::get_if<std::string>(&直接值->材料) : nullptr;
    return 字段.所属节点 == 节点 && 字段.字段节点 == 节点 && 字符串 && *字符串 == 标记;
}

} // namespace

基础结构操作状态 发表基础结构自键(
    基础数据集& 数据, std::span<const 基础自键定义> 定义组) {
    using S = 基础结构操作状态;
    using A = 基础节点组追加状态;
    if (定义组.empty()) return S::入口拒绝;
    try {
        std::vector<稳定编码> 编码组;
        std::map<稳定编码, std::string_view> 待登记;
        std::set<std::string_view> 标记组;
        编码组.reserve(定义组.size());
        for (const auto& 项 : 定义组) {
            if (!有效(项.节点) || 项.标记.empty() || !标记组.insert(项.标记).second
                || !待登记.emplace(项.节点, 项.标记).second)
                return S::入口拒绝;
            编码组.push_back(项.节点);
        }
        auto 读回 = 数据.查询节点组完整结构(编码组);
        if (读回.状态 != S::已完成) return 读回.状态;
        if (读回.节点组.size() != 定义组.size()) return S::内部不一致;

        基础节点组追加请求 请求;
        std::set<稳定编码> 已检查;
        for (auto& 项 : 读回.节点组) {
            const auto 键 = 项.查询节点;
            const auto 声明 = 待登记.find(键);
            if (!项.快照 || 项.快照->结构.节点.编码 != 键 || 声明 == 待登记.end()
                || !已检查.insert(键).second) return S::内部不一致;
            const auto& 字段 = 项.快照->结构.字段组;
            const auto 同键 = [&](const auto& 值) { return 值.字段节点 == 键; };
            const auto 已有 = std::ranges::find_if(字段, 同键);
            if (已有 != 字段.end()) {
                if (!是精确自键(*已有, 键, 声明->second)
                    || std::find_if(std::next(已有), 字段.end(), 同键) != 字段.end())
                    return S::内部不一致;
                continue;
            }
            请求.预期联合节点组.push_back(std::move(*项.快照));
            请求.只读预期.节点组.push_back({键});
            请求.只读预期.字段集合组.push_back({键, 键, {}, {}});
            请求.追加字段组.push_back({键, 键, 基础值{std::string(声明->second)}});
        }
        if (请求.追加字段组.empty()) return S::已完成;
        if (请求.追加字段组.size() != 定义组.size()) return S::内部不一致;
        const auto 写入 = 数据.原子追加节点组(请求);
        if (写入.状态 != A::已完成) {
            if (写入.状态 == A::资源失败) return S::资源失败;
            return S::内部不一致;
        }
        return S::已完成;
    } catch (const std::bad_alloc&) {
        return S::资源失败;
    } catch (const std::length_error&) {
        return S::资源失败;
    }
}

基础结构自键读回 读取基础结构自键(
    const 基础持久视图& 视图, std::span<const std::string_view> 标记组) {
    using S = 基础结构操作状态;
    if (标记组.empty()) return {S::入口拒绝};
    try {
        std::set<std::string_view> 声明;
        std::set<稳定编码> 已见;
        std::vector<稳定编码> 节点组;
        节点组.reserve(标记组.size());
        for (const auto 标记 : 标记组) {
            if (标记.empty() || !声明.insert(标记).second) return {S::入口拒绝};
            const auto 标记字段 = 视图.查询自键标记(标记);
            if (标记字段.empty()) return {S::节点不存在};
            if (标记字段.size() != 1) return {S::内部不一致};
            const auto 键 = 标记字段.front().所属节点;
            if (!有效(键) || !已见.insert(键).second) return {S::内部不一致};
            const auto 正式字段 = 视图.结构().查询字段(键, 键);
            if (正式字段.size() != 1 || 正式字段.front() != 标记字段.front()
                || !是精确自键(正式字段.front(), 键, 标记)) return {S::内部不一致};
            节点组.push_back(键);
        }
        return {S::已完成, std::move(节点组)};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    }
}

void 基础持久运行包::建立自键索引(基础持久视图& 视图) {
    for (const auto& [编码, 字段] : 视图.结构().字段关系_) {
        if (字段.所属节点 != 字段.字段节点) continue;
        const auto* 直接值 = std::get_if<基础值>(&字段.内容);
        const auto* 字符串 = 直接值 ? std::get_if<std::string>(&直接值->材料) : nullptr;
        if (字符串) 视图.自键标记_.emplace(*字符串, &字段);
    }
}

状态 基础持久运行包::绑定恢复权威(基础数据集& 入口,
    const std::shared_ptr<基础持久运行包>& 会话) {
    if (!会话 || !会话->读取()) return 状态::入口拒绝;
    std::unique_lock 锁(入口.互斥_);
    if (入口.持久会话_) return 入口.持久会话_ == 会话 ? 状态::已读取 : 状态::入口拒绝;
    if (入口.下一个编码_ != 1 || 入口.封存实例身份_
        || !入口.节点_.empty() || !入口.外部关系_.empty() || !入口.字段关系_.empty())
        return 状态::入口拒绝;
    入口.持久会话_ = 会话;
    return 状态::已读取;
}

std::shared_ptr<基础持久运行包> 基础持久运行包::读取已绑定会话(const 基础数据集& 入口) {
    std::shared_lock 锁(入口.互斥_);
    return 入口.持久会话_;
}

bool 基础持久运行包::可开始首份(const 基础数据集& 源) {
    const std::shared_lock 锁(源.互斥_);
    return !源.持久会话_ && 源.下一个编码_ == 1 && 源.节点_.empty()
        && 源.外部关系_.empty() && 源.字段关系_.empty();
}

std::pair<状态, std::unique_ptr<const 基础持久首份候选>> 基础持久运行包::准备首份(
    const 基础数据集& 源) const {
    if (读取()) return {状态::入口拒绝, nullptr};
    try {
        基础快照映像 映像;
        const auto 随机 = BCryptGenRandom(nullptr, 映像.数据集身份.data(),
            static_cast<ULONG>(映像.数据集身份.size()), BCRYPT_USE_SYSTEM_PREFERRED_RNG);
        if (随机 != 0 || std::ranges::all_of(映像.数据集身份, [](auto 值) { return 值 == 0; }))
            return {状态::资源失败, nullptr};
        {
            const std::shared_lock 锁(源.互斥_);
            if (源.节点_.empty()) return {状态::入口拒绝, nullptr};
            映像.下一个编码 = 源.下一个编码_;
            拷贝权威记录(源.节点_, 映像.节点组);
            拷贝权威记录(源.外部关系_, 映像.外部关系组);
            拷贝权威记录(源.字段关系_, 映像.字段关系组);
        }
        auto [编码, 字节] = 编码基础快照(映像);
        if (编码 != 状态::已读取) return {编码, nullptr};
        auto [准入, 视图] = 准备(字节);
        if (准入 != 状态::已读取) return {准入, nullptr};
        auto 候选 = std::unique_ptr<基础持久首份候选>(new 基础持久首份候选);
        候选->会话身份_ = 封存身份_;
        候选->视图_ = std::move(视图);
        候选->字节_ = std::move(字节);
        return {状态::已读取, std::move(候选)};
    } catch (const std::bad_alloc&) {
        return {状态::资源失败, nullptr};
    } catch (const std::length_error&) {
        return {状态::资源失败, nullptr};
    }
}

状态 基础持久运行包::提交首份(const 基础持久首份候选& 候选) {
    if (提交中_.test_and_set(std::memory_order_acquire)) return 状态::提交占用;
    const 提交资格释放 资格{提交中_};
    if (发布未决_) return 状态::发布结果未知;
    if (读取() || 候选.会话身份_ != 封存身份_) return 状态::入口拒绝;
    return 发表已准备(候选.视图_, 候选.字节_);
}

基础片段封存结果 基础持久运行包::封存追加(const 基础节点组追加请求& 请求) const {
    基础数据集 封存环境;
    封存环境.封存实例身份_ = 封存身份_;
    return 封存环境.封存原子追加片段(请求);
}

std::unique_ptr<基础数据集> 基础持久运行包::复制追加草稿(
    const 基础持久视图& 原视图, const std::shared_ptr<const int>& 片段身份) {
    auto 草稿 = std::make_unique<基础数据集>();
    const auto& 原结构 = 原视图.结构();
    草稿->封存实例身份_ = 片段身份;
    草稿->下一个编码_ = 原结构.下一个编码_;
    草稿->节点_ = 原结构.节点_;
    草稿->外部关系_ = 原结构.外部关系_;
    草稿->字段关系_ = 原结构.字段关系_;
    草稿->所属字段索引_ = 原结构.所属字段索引_;
    草稿->目标字段索引_ = 原结构.目标字段索引_;
    草稿->入向字段索引_ = 原结构.入向字段索引_;
    草稿->字段节点索引_ = 原结构.字段节点索引_;
    草稿->源关系索引_ = 原结构.源关系索引_;
    草稿->目标关系索引_ = 原结构.目标关系索引_;
    return 草稿;
}

std::shared_ptr<基础持久视图> 基础持久运行包::构成追加视图(
    const 基础持久视图& 原视图, std::unique_ptr<基础数据集> 草稿) {
    auto 后 = std::shared_ptr<基础持久视图>(new 基础持久视图);
    后->身份_ = 原视图.数据集身份();
    后->下一个编码_ = 草稿->下一个编码_;
    后->结构_ = std::move(草稿);
    return 后;
}

std::pair<状态, std::unique_ptr<基础持久追加候选>> 基础持久运行包::开始追加候选(const 视图& 预期) const {
    const auto 前 = 读取();
    if (前 != 预期) return {状态::前提已变化, nullptr};
    if (!前) return {状态::入口拒绝, nullptr};
    try {
        auto 候选 = std::unique_ptr<基础持久追加候选>(new 基础持久追加候选);
        auto& 材料 = *候选->内容_;
        材料.会话身份 = 封存身份_;
        材料.候选身份 = std::make_shared<const int>(0);
        材料.原视图 = 前;
        材料.草稿 = 复制追加草稿(*前, 材料.候选身份);
        return {状态::已读取, std::move(候选)};
    } catch (const std::bad_alloc&) {
        return {状态::资源失败, nullptr};
    } catch (const std::length_error&) {
        return {状态::资源失败, nullptr};
    }
}

状态 基础持久运行包::核验候选基线(const 基础持久追加候选& 候选, const 视图& 预期) const noexcept {
    const auto& 材料 = *候选.内容_;
    if (!预期 || !材料.可使用(封存身份_)) return 状态::入口拒绝;
    return 材料.原视图 == 预期 && 读取() == 预期 ? 状态::已读取 : 状态::前提已变化;
}

std::pair<基础节点组追加状态, std::optional<基础候选封存片段>> 基础持久运行包::封存候选片段(
    const 基础持久追加候选& 候选, const 基础节点组追加请求& 请求,
    std::span<const 基础候选节点凭据> 引用) const {
    using S = 基础节点组追加状态;
    const auto& 材料 = *候选.内容_;
    if (!材料.可使用(封存身份_)
        || (请求.新节点组.empty() && 请求.追加字段组.empty() && 请求.替换字段组.empty())
        || !请求.预期既有节点组.empty() || !请求.容许新增入向预期组.empty()
        || !请求.只读预期.字段集合组.empty() || !请求.只读预期.外部关系集合组.empty()
        || !请求.删除字段关系组.empty() || !请求.删除节点组.empty() || !请求.删除外部关系组.empty()
        || !请求.窄写字段键组.empty() || !请求.窄关系端点组.empty() || !请求.当前追加字段键组.empty()
        || !请求.当前字段赋值组.empty() || !请求.当前整数递增组.empty()) return {S::入口拒绝, {}};
    try {
        std::set<稳定编码> 提供引用, 实际候选引用;
        for (const auto& 凭据 : 引用) {
            if (凭据.候选身份_ != 材料.候选身份 || 凭据.阶段_ >= 材料.下一阶段
                || 凭据.回执位置_ >= 材料.回执组.size()) return {S::入口拒绝, {}};
            const auto& 阶段回执 = 材料.回执组[凭据.回执位置_];
            const auto& 新节点 = 阶段回执.回执.新节点组();
            if (阶段回执.阶段 != 凭据.阶段_ || 凭据.局部槽_ >= 新节点.size()
                || 新节点[凭据.局部槽_] != 凭据.编码_ || !提供引用.insert(凭据.编码_).second)
                return {S::入口拒绝, {}};
        }
        const auto 核验节点 = [&](稳定编码 编码) {
            if (材料.原视图->结构().节点存在(编码)) return true;
            if (!提供引用.contains(编码) || !材料.草稿->节点存在(编码)) return false;
            实际候选引用.insert(编码);
            return true;
        };
        const auto 核验内容 = [&](const auto& 值) {
            const auto* 编码 = std::get_if<稳定编码>(&值);
            return !编码 || 核验节点(*编码);
        };
        for (const auto& 预期 : 请求.预期联合节点组)
            if (!核验节点(预期.结构.节点.编码)) return {S::入口拒绝, {}};
        for (const auto& 预期 : 请求.只读预期.节点组)
            if (!核验节点(预期.编码)) return {S::入口拒绝, {}};

        std::vector<基础候选封存片段::内容::父边材料> 父边组;
        if (!请求.追加外部关系组.empty()) {
            std::set<稳定编码> 联合预期节点;
            for (const auto& 预期 : 请求.预期联合节点组)
                联合预期节点.insert(预期.结构.节点.编码);
            std::map<std::size_t, std::array<稳定编码, 3>> 子槽父边;
            父边组.reserve(请求.追加外部关系组.size());
            for (const auto& 边 : 请求.追加外部关系组) {
                const auto* 父 = std::get_if<稳定编码>(&边.源节点);
                const auto* 子 = std::get_if<基础组内节点引用>(&边.目标节点);
                if (边.类型 != 基础外部关系类型::父子 || 边.角色或顺序 < 0 || 边.角色或顺序 > 2
                    || !父 || !有效(*父) || !联合预期节点.contains(*父)
                    || !子 || 子->索引 >= 请求.新节点组.size())
                    return {S::入口拒绝, {}};
                auto& 同角色父 = 子槽父边[子->索引][static_cast<std::size_t>(边.角色或顺序)];
                if (有效(同角色父)) return {S::入口拒绝, {}};
                同角色父 = *父;
                // 父端已随完整联合预期核验节点身份并计入凭据消费。
                父边组.push_back({*父, 子->索引, 边.角色或顺序});
            }
            for (const auto& [子槽, 父] : 子槽父边) {
                const bool 单边 = 有效(父[0]) && !有效(父[1]) && !有效(父[2]);
                const bool 成对 = !有效(父[0]) && 有效(父[1]) && 有效(父[2]) && 父[1] != 父[2];
                if (!单边 && !成对) return {S::入口拒绝, {}};
            }
        }

        std::vector<std::pair<稳定编码, 稳定编码>> 追加写键;
        std::vector<std::vector<稳定编码>> 初始字段键(请求.新节点组.size());
        追加写键.reserve(请求.追加字段组.size());
        for (const auto& 字段 : 请求.追加字段组) {
            if (!核验节点(字段.所属节点) || !核验节点(字段.字段节点) || !核验内容(字段.内容))
                return {S::入口拒绝, {}};
            追加写键.emplace_back(字段.所属节点, 字段.字段节点);
        }
        for (std::size_t i = 0; i < 请求.新节点组.size(); ++i) {
            const auto& 节点 = 请求.新节点组[i];
            if (节点.自键标记) return {S::入口拒绝, {}};
            auto& 键组 = 初始字段键[i];
            键组.reserve(节点.字段组.size() + 节点.待解析U64字段.has_value());
            for (const auto& 字段 : 节点.字段组) {
                if (!核验节点(字段.字段节点) || !核验内容(字段.内容)) return {S::入口拒绝, {}};
                键组.push_back(字段.字段节点);
            }
            if (const auto& 字段 = 节点.待解析U64字段) {
                if (!核验节点(字段->字段节点) || !std::ranges::all_of(字段->元素组, 核验内容))
                    return {S::入口拒绝, {}};
                键组.push_back(字段->字段节点);
            }
        }
        if (请求.替换字段组.empty() && 实际候选引用 != 提供引用) return {S::入口拒绝, {}};
        auto 封存 = 材料.草稿->封存原子追加片段(请求);
        if (封存.状态 != S::已完成) return {封存.状态, {}};
        if (!封存.片段) return {S::内部不一致, {}};

        std::vector<基础候选封存片段::内容::替换材料> 替换组;
        if (!请求.替换字段组.empty()) {
            // 底座已核验完整联合预期和新旧引用，本处登记候选所需的凭据与读回材料。
            std::map<稳定编码, const 基础字段关系*> 原字段;
            for (const auto& 预期 : 请求.预期联合节点组)
                for (const auto& 字段 : 预期.结构.字段组)
                    原字段.emplace(字段.编码, &字段);

            替换组.reserve(请求.替换字段组.size());
            for (const auto& 替换 : 请求.替换字段组) {
                const auto 位置 = 原字段.find(替换.字段关系);
                if (位置 == 原字段.end()) return {S::内部不一致, {}};
                const auto& 字段 = *位置->second;
                if (!核验节点(字段.字段节点) || !核验内容(字段.内容) || !核验内容(替换.新内容))
                    return {S::入口拒绝, {}};
                替换组.push_back({字段, 替换.新内容});
            }
            if (实际候选引用 != 提供引用) return {S::入口拒绝, {}};
        }
        auto 片段材料 = std::make_shared<基础候选封存片段::内容>(基础候选封存片段::内容{
            材料.候选身份, 材料.下一阶段, std::move(*封存.片段),
            std::move(追加写键), std::move(初始字段键), std::move(替换组), std::move(父边组)});
        return {S::已完成, 基础候选封存片段{std::move(片段材料)}};
    } catch (const std::bad_alloc&) {
        return {S::资源失败, {}};
    } catch (const std::length_error&) {
        return {S::资源失败, {}};
    }
}

基础节点组追加状态 基础持久运行包::追加候选阶段(基础持久追加候选& 候选,
    std::span<const 基础候选封存片段> 片段组) const {
    using S = 基础节点组追加状态;
    auto& 材料 = *候选.内容_;
    if (!材料.可使用(封存身份_)) return S::入口拒绝;
    const auto 失败 = [&](S 原因) {
        材料.失效();
        return 原因;
    };
    if (片段组.empty()) return 失败(S::入口拒绝);
    try {
        std::vector<基础封存追加片段> 追加片段;
        追加片段.reserve(片段组.size());
        const auto 已写 = [&](const auto& 键) { return 材料.写键.contains(键); };
        for (const auto& 片段 : 片段组) {
            const auto& 项 = *片段.内容_;
            if (项.候选身份 != 材料.候选身份 || 项.阶段 != 材料.下一阶段
                || std::ranges::any_of(项.追加写键, 已写)
                || std::ranges::any_of(项.替换组, [&](const auto& 替换) {
                    const auto& 字段 = 替换.旧字段;
                    return 材料.写键.contains({字段.所属节点, 字段.字段节点});
                }))
                return 失败(S::入口拒绝);
            追加片段.push_back(项.片段);
        }
        auto 组合 = 材料.草稿->原子追加封存片段组(追加片段);
        if (组合.状态 != S::已完成) return 失败(组合.状态);
        if (组合.片段回执组.size() != 片段组.size()) return 失败(S::内部不一致);
        for (std::size_t i = 0; i < 片段组.size(); ++i) {
            const auto& 项 = *片段组[i].内容_;
            auto& 回执 = 组合.片段回执组[i];
            const auto& 新节点 = 回执.新节点组();
            const auto& 初始字段 = 回执.新节点初始字段关系组();
            const auto& 外部边 = 回执.追加外部关系组();
            if (!回执.对应片段(项.片段) || 新节点.size() != 项.初始字段键.size()
                || 初始字段.size() != 新节点.size() || 回执.追加字段关系组().size() != 项.追加写键.size()
                || 外部边.size() != 项.父边组.size())
                return 失败(S::内部不一致);
            for (std::size_t j = 0; j < 外部边.size(); ++j) {
                const auto 编码 = 外部边[j];
                const auto& 预期 = 项.父边组[j];
                if (!有效(编码) || 预期.子槽 >= 新节点.size() || !有效(新节点[预期.子槽]))
                    return 失败(S::内部不一致);
                const auto 位置 = 材料.草稿->外部关系_.find(编码.值);
                const 基础外部关系 应有{编码, 预期.父, 新节点[预期.子槽], 基础外部关系类型::父子, 预期.角色};
                if (位置 == 材料.草稿->外部关系_.end() || 位置->second != 应有)
                    return 失败(S::内部不一致);
            }
            // 私有草稿由同一候选同步串行使用，按原关系编码直接读回，避免复制字段内容。
            for (const auto& 替换 : 项.替换组) {
                const auto& 旧 = 替换.旧字段;
                const auto 位置 = 材料.草稿->字段关系_.find(旧.编码.值);
                if (位置 == 材料.草稿->字段关系_.end()) return 失败(S::内部不一致);
                const auto& 实际 = 位置->second;
                if (实际.编码 != 旧.编码 || 实际.所属节点 != 旧.所属节点
                    || 实际.字段节点 != 旧.字段节点 || 实际.内容 != 替换.新内容)
                    return 失败(S::内部不一致);
            }
            for (const auto& 替换 : 项.替换组)
                材料.写键.emplace(替换.旧字段.所属节点, 替换.旧字段.字段节点);
            for (std::size_t j = 0; j < 新节点.size(); ++j) {
                if (!有效(新节点[j]) || 初始字段[j].size() != 项.初始字段键[j].size())
                    return 失败(S::内部不一致);
                for (const auto 键 : 项.初始字段键[j]) 材料.写键.emplace(新节点[j], 键);
            }
            材料.写键.insert(项.追加写键.begin(), 项.追加写键.end());
            材料.回执组.push_back({材料.下一阶段, std::move(回执)});
        }
        ++材料.下一阶段;
        return S::已完成;
    } catch (const std::bad_alloc&) {
        return 失败(S::资源失败);
    } catch (const std::length_error&) {
        return 失败(S::资源失败);
    }
}

std::pair<状态, std::optional<基础外部关系>> 基础持久运行包::换挂候选角色零父边(
    基础持久追加候选& 候选, const 视图& 原视图, const 基础候选角色零换父请求& 请求,
    std::span<const 基础候选节点凭据> 引用) const noexcept {
    using B = 基础结构操作状态;
    using R = std::pair<状态, std::optional<基础外部关系>>;
    auto& 材料 = *候选.内容_;
    if (!材料.可使用(封存身份_)) return {状态::入口拒绝, {}};
    const auto 失败 = [&](状态 原因) -> R {
        材料.失效();
        return {原因, {}};
    };
    try {
        const auto 基线 = 核验候选基线(候选, 原视图);
        if (基线 != 状态::已读取) return 失败(基线);
        const auto& 旧边 = 请求.原父边;
        const auto 原父 = 旧边.源节点, 子 = 旧边.目标节点, 新父 = 请求.新父;
        const auto 父子 = 基础外部关系类型::父子;
        if (!有效(旧边.编码) || !有效(原父) || !有效(子) || !有效(新父)
            || 原父 == 子 || 原父 == 新父 || 子 == 新父 || 旧边.类型 != 父子 || 旧边.角色或顺序 != 0
            || 材料.已换挂子.contains(子)) return 失败(状态::入口拒绝);
        const auto& 原结构 = 原视图->结构();
        if (!原结构.节点存在(原父) || !原结构.节点存在(子)
            || 原结构.查询关系(旧边.编码) != 旧边) return 失败(状态::结构冲突);
        if (原结构.节点存在(新父)) {
            if (!引用.empty()) return 失败(状态::入口拒绝);
        } else {
            if (引用.size() != 1) return 失败(状态::入口拒绝);
            const auto& 凭据 = 引用.front();
            if (凭据.候选身份_ != 材料.候选身份 || 凭据.阶段_ >= 材料.下一阶段
                || 凭据.回执位置_ >= 材料.回执组.size() || 凭据.编码_ != 新父)
                return 失败(状态::入口拒绝);
            const auto& 回执 = 材料.回执组[凭据.回执位置_];
            const auto& 节点组 = 回执.回执.新节点组();
            if (回执.阶段 != 凭据.阶段_ || 凭据.局部槽_ >= 节点组.size()
                || 节点组[凭据.局部槽_] != 新父) return 失败(状态::入口拒绝);
        }
        const std::array 端点{原父, 子, 新父};
        const auto 读端点 = [&](状态 结构错误) {
            auto 批 = 材料.草稿->查询节点组完整结构({原父, 子, 新父});
            if (批.状态 == B::资源失败) throw 状态::资源失败;
            if (批.状态 == B::内部不一致) throw 状态::内部不一致;
            if (批.状态 != B::已完成 || 批.节点组.size() != 端点.size()) throw 结构错误;
            std::array<基础联合节点快照, 3> 快照;
            for (std::size_t i = 0; i < 端点.size(); ++i) {
                auto 项 = std::ranges::find(批.节点组, 端点[i], &基础联合节点读取项::查询节点);
                if (项 == 批.节点组.end() || !项->快照 || 项->快照->结构.节点.编码 != 端点[i])
                    throw 结构错误;
                快照[i] = std::move(*项->快照);
            }
            return 快照;
        };
        const auto 核同 = [](const auto& A, const auto& C) {
            for (std::size_t i = 0; i < A.size(); ++i)
                if (A[i].结构.节点 != C[i].结构.节点 || A[i].结构.字段组 != C[i].结构.字段组
                    || A[i].入向字段组 != C[i].入向字段组
                    || A[i].入向外部关系组 != C[i].入向外部关系组
                    || A[i].出向外部关系组 != C[i].出向外部关系组) return false;
            return true;
        };
        if (材料.草稿->查询关系(旧边.编码) != 旧边) return 失败(状态::内部不一致);
        auto 原快照 = 读端点(状态::结构冲突);
        if (std::ranges::count(原快照[0].出向外部关系组, 旧边) != 1
            || std::ranges::count(原快照[1].入向外部关系组, 旧边) != 1)
            return 失败(状态::内部不一致);
        if (std::ranges::count(原快照[1].入向外部关系组, 父子, &基础外部关系::类型) != 1
            || std::ranges::any_of(原快照[2].出向外部关系组, [&](const auto& 边) {
                return 边.目标节点 == 子 && 边.类型 == 父子 && 边.角色或顺序 == 0;
            }) || !核同(原快照, 请求.联合预期)) return 失败(状态::结构冲突);

        const auto 阶段前基线 = 核验候选基线(候选, 原视图);
        if (阶段前基线 != 状态::已读取) return 失败(阶段前基线);
        if (材料.下一阶段 == (std::numeric_limits<std::size_t>::max)()) return 失败(状态::资源失败);
        材料.已换挂子.insert(子);
        const auto 高水位 = 材料.草稿->下一个编码_;
        const auto 改挂 = 材料.草稿->修改关系受检(旧边.编码, 新父, 子, 父子, 0);
        if (改挂 == B::入口拒绝) return 失败(状态::入口拒绝);
        if (改挂 == B::资源失败) return 失败(状态::资源失败);
        if (改挂 != B::已完成) return 失败(状态::内部不一致);
        const 基础外部关系 新边{旧边.编码, 新父, 子, 父子, 0};
        const auto 实际边 = 材料.草稿->查询关系(旧边.编码);
        if (实际边 != 新边 || 材料.草稿->下一个编码_ != 高水位) return 失败(状态::内部不一致);
        auto 后快照 = 读端点(状态::内部不一致);
        if (std::erase(原快照[0].出向外部关系组, 旧边) != 1 || std::erase(原快照[1].入向外部关系组, 旧边) != 1
            || std::erase(后快照[2].出向外部关系组, 新边) != 1 || std::erase(后快照[1].入向外部关系组, 新边) != 1
            || !核同(原快照, 后快照)) return 失败(状态::内部不一致);
        const auto 末次 = 核验候选基线(候选, 原视图);
        if (末次 != 状态::已读取) return 失败(末次);
        ++材料.下一阶段;
        return {状态::已读取, 实际边};
    } catch (状态 原因) { return 失败(原因); }
    catch (const std::bad_alloc&) { return 失败(状态::资源失败); }
    catch (const std::length_error&) { return 失败(状态::资源失败); }
    catch (...) { return 失败(状态::内部不一致); }
}

std::pair<基础节点组追加状态, std::optional<基础候选节点凭据>> 基础持久运行包::读取候选新节点(
    const 基础持久追加候选& 候选, const 基础候选封存片段& 片段, std::size_t 局部槽) const {
    using S = 基础节点组追加状态;
    const auto& 材料 = *候选.内容_;
    const auto& 项 = *片段.内容_;
    if (!材料.可使用(封存身份_) || 项.候选身份 != 材料.候选身份 || 项.阶段 >= 材料.下一阶段)
        return {S::入口拒绝, {}};
    for (std::size_t i = 0; i < 材料.回执组.size(); ++i) {
        const auto& 阶段回执 = 材料.回执组[i];
        if (阶段回执.阶段 != 项.阶段 || !阶段回执.回执.对应片段(项.片段)) continue;
        const auto& 节点组 = 阶段回执.回执.新节点组();
        if (局部槽 >= 节点组.size()) return {S::入口拒绝, {}};
        基础候选节点凭据 凭据;
        凭据.候选身份_ = 材料.候选身份;
        凭据.阶段_ = 项.阶段;
        凭据.回执位置_ = i;
        凭据.局部槽_ = 局部槽;
        凭据.编码_ = 节点组[局部槽];
        return {S::已完成, 凭据};
    }
    return {S::入口拒绝, {}};
}

std::pair<状态, 基础联合节点查询结果> 基础持久运行包::读取候选节点组(
    const 基础持久追加候选& 候选, const std::vector<稳定编码>& 节点组) const {
    using S = 基础结构操作状态;
    const auto& 材料 = *候选.内容_;
    if (!材料.可使用(封存身份_)) return {状态::入口拒绝, {}};
    auto 结果 = 材料.草稿->查询节点组完整结构(节点组);
    if (结果.状态 == S::已完成) return {状态::已读取, std::move(结果)};
    if (结果.状态 == S::资源失败) return {状态::资源失败, {S::资源失败, {}}};
    if (结果.状态 == S::内部不一致) return {状态::内部不一致, {S::内部不一致, {}}};
    return {状态::结构拒绝, {结果.状态, {}}};
}

std::pair<状态, std::vector<基础字段关系>> 基础持久运行包::读取候选目标字段(
    const 基础持久追加候选& 候选, 稳定编码 目标节点, 稳定编码 字段节点) const {
    const auto& 材料 = *候选.内容_;
    if (!材料.可使用(封存身份_) || !有效(目标节点) || !有效(字段节点)) return {状态::入口拒绝, {}};
    if (!材料.草稿->节点存在(目标节点) || !材料.草稿->节点存在(字段节点)) return {状态::结构拒绝, {}};
    try {
        return {状态::已读取, 材料.草稿->查询目标字段(目标节点, 字段节点)};
    } catch (const std::bad_alloc&) {
        return {状态::资源失败, {}};
    } catch (const std::length_error&) {
        return {状态::资源失败, {}};
    }
}

状态 基础持久运行包::冻结追加候选(基础持久追加候选& 候选) const {
    auto& 材料 = *候选.内容_;
    if (!材料.可使用(封存身份_)) return 状态::入口拒绝;
    const auto 失败 = [&](状态 原因) {
        材料.失效();
        return 原因;
    };
    if (材料.回执组.empty() && 材料.已换挂子.empty()) return 失败(状态::入口拒绝);
    if (提交中_.test_and_set(std::memory_order_acquire)) return 状态::提交占用;
    const 提交资格释放 资格{提交中_};
    if (发布未决_) return 失败(状态::发布结果未知);
    if (读取() != 材料.原视图) return 失败(状态::前提已变化);
    try {
        auto 后 = 构成追加视图(*材料.原视图, std::move(材料.草稿));
        const auto 变化 = 校验变更(*材料.原视图, *后);
        if (变化 != 状态::已读取) return 失败(状态::内部不一致);
        建立自键索引(*后);
        材料.冻结视图 = std::move(后);
        return 状态::已读取;
    } catch (const std::bad_alloc&) {
        return 失败(状态::资源失败);
    } catch (const std::length_error&) {
        return 失败(状态::资源失败);
    }
}

基础持久追加结果 基础持久运行包::提交冻结追加候选(基础持久追加候选& 候选) {
    auto& 材料 = *候选.内容_;
    if (材料.会话身份 != 封存身份_ || !材料.原视图 || !材料.冻结视图 || 材料.草稿)
        return {状态::入口拒绝};
    if (提交中_.test_and_set(std::memory_order_acquire)) return {状态::提交占用};
    const 提交资格释放 资格{提交中_};
    const auto 失败 = [&](状态 原因) noexcept -> 基础持久追加结果 {
        材料.失效();
        return {原因};
    };
    if (发布未决_) return 失败(状态::发布结果未知);
    if (读取() != 材料.原视图) return 失败(状态::前提已变化);
    try {
        const auto& 后 = *材料.冻结视图;
        if (校验变更(*材料.原视图, 后) != 状态::已读取) return 失败(状态::内部不一致);
        基础快照映像 映像;
        映像.数据集身份 = 后.数据集身份();
        映像.下一个编码 = 后.下一个编码();
        拷贝权威记录(后.结构().节点_, 映像.节点组);
        拷贝权威记录(后.结构().外部关系_, 映像.外部关系组);
        拷贝权威记录(后.结构().字段关系_, 映像.字段关系组);
        const auto [编码, 字节] = 编码基础快照(映像);
        if (编码 != 状态::已读取)
            return 失败(编码 == 状态::资源失败 ? 编码 : 状态::内部不一致);

        基础持久追加结果 结果{状态::已提交, 基础节点组追加状态::已完成};
        结果.回执组.reserve(材料.回执组.size());
        for (const auto& 阶段 : 材料.回执组) 结果.回执组.push_back(阶段.回执);

        const auto 提交状态 = 发表已准备(材料.冻结视图, 字节);
        if (提交状态 != 状态::已提交) return 失败(提交状态);
        材料.失效();
        return 结果;
    } catch (const std::bad_alloc&) {
        return 失败(状态::资源失败);
    } catch (const std::length_error&) {
        return 失败(状态::资源失败);
    }
}

基础持久追加结果 基础持久运行包::提交追加(
    const 视图& 预期, const std::vector<基础封存追加片段>& 片段组) {
    return 应用并发表追加(预期, 片段组, false);
}

基础持久追加结果 基础持久运行包::应用并发表追加(
    const 视图& 预期, const std::vector<基础封存追加片段>& 片段组, bool 核验未决) {
    using 结构状态 = 基础节点组追加状态;
    if (提交中_.test_and_set(std::memory_order_acquire)) return {状态::提交占用};
    const 提交资格释放 资格{提交中_};
    if (发布未决_) return {状态::发布结果未知};
    const auto 前 = 读取();
    if (前 != 预期) return {状态::前提已变化};
    if (!前) return {状态::入口拒绝};
    try {
        auto 草稿 = 复制追加草稿(*前, 封存身份_);

        auto 组合 = 草稿->原子追加封存片段组(片段组);
        if (组合.状态 != 结构状态::已完成) {
            const auto 原因 = 组合.状态 == 结构状态::资源失败 ? 状态::资源失败 : 状态::结构拒绝;
            return {原因, 组合.状态};
        }

        auto 后 = 构成追加视图(*前, std::move(草稿));
        const auto 变化 = 校验变更(*前, *后);
        if (变化 == 状态::无变化) return {变化, 组合.状态, std::move(组合.片段回执组)};
        if (变化 != 状态::已读取) return {状态::内部不一致};

        基础快照映像 映像;
        映像.数据集身份 = 后->数据集身份();
        映像.下一个编码 = 后->下一个编码();
        拷贝权威记录(后->结构().节点_, 映像.节点组);
        拷贝权威记录(后->结构().外部关系_, 映像.外部关系组);
        拷贝权威记录(后->结构().字段关系_, 映像.字段关系组);
        const auto [编码, 字节] = 编码基础快照(映像);
        if (编码 != 状态::已读取)
            return {编码 == 状态::资源失败 ? 编码 : 状态::内部不一致};
        建立自键索引(*后);
        const auto 提交状态 = 发表已准备(std::move(后), 字节, 核验未决);
        if (提交状态 != 状态::已提交) return {提交状态};
        return {提交状态, 组合.状态, std::move(组合.片段回执组)};
    } catch (const std::bad_alloc&) {
        return {状态::资源失败};
    } catch (const std::length_error&) {
        return {状态::资源失败};
    }
}

} // namespace 海中鱼巣
