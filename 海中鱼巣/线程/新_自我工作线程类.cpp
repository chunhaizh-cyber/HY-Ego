#include "新_自我工作线程类.h"
#include "自我.独立学习交接.h"

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <new>
#include <thread>

namespace 海中鱼巣 {
namespace {
std::chrono::milliseconds 有界时长(std::uint64_t 毫秒) noexcept {
    const auto 最大 = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::duration::max() / 4).count();
    return std::chrono::milliseconds((std::min)(
        毫秒, static_cast<std::uint64_t>(最大)));
}
}

struct 新_自我工作线程类::实现 final {
    实现(std::function<void()> 通知) noexcept
        : 完成通知(std::move(通知)) {}

    std::function<void()> 完成通知;
    mutable std::mutex 互斥;
    std::mutex 加入互斥;
    std::condition_variable 变化;
    std::thread 线程;
    新自我工作生命周期 生命周期 = 新自我工作生命周期::未启动;
    bool 创建已尝试 = false;
    bool 已进入 = false;
    bool 停止 = false;
    bool 已完成 = false;
    bool 已加入 = false;

    struct 工作项 final {
        struct 学习项 final {
            std::shared_ptr<const 新学习取材请求> 请求;
            std::promise<std::shared_ptr<const 新学习取材结果>> 承诺;
            std::shared_future<std::shared_ptr<const 新学习取材结果>> 结果 = 承诺.get_future().share();
        };
        std::unique_ptr<学习项> 学习;
        bool 已开始 = false;
        bool 已结束 = false;
    };
    std::shared_ptr<工作项> 活动;

    新自我工作操作结果 操作结果(新自我工作操作状态 状态) const noexcept {
        return {状态, 生命周期};
    }

    void 通知完成() noexcept {
        if (!完成通知) return;
        try { 完成通知(); } catch (...) {}
    }

    void 运行() noexcept {
        try {
            std::unique_lock 锁(互斥);
            已进入 = true;
            变化.notify_all();
            while (!停止) {
                if (!活动 || 活动->已开始 || 活动->已结束) {
                    生命周期 = 新自我工作生命周期::等待工作;
                    变化.wait(锁, [this] {
                        return 停止 || (活动 && !活动->已开始 && !活动->已结束);
                    });
                    continue;
                }
                const auto 项 = 活动;
                项->已开始 = true;
                生命周期 = 新自我工作生命周期::处理工作;
                锁.unlock();
                    auto 结果 = 读取独立学习交接(*项->学习->请求);
                    锁.lock();
                    项->学习->承诺.set_value(std::move(结果));
                项->已结束 = true;
                变化.notify_all();
                锁.unlock();
                通知完成();
                锁.lock();
            }
            生命周期 = 新自我工作生命周期::停止中;
            if (活动 && 活动->学习 && !活动->已结束) {
                活动->学习->承诺.set_value(nullptr);
                活动->已结束 = true;
            }
            生命周期 = 新自我工作生命周期::已停止;
            已完成 = true;
            变化.notify_all();
        } catch (...) {
            try {
                std::lock_guard 锁(互斥);
                生命周期 = 新自我工作生命周期::内部错误;
                if (活动 && 活动->学习 && !活动->已结束) {
                    活动->学习->承诺.set_value(nullptr);
                    活动->已结束 = true;
                }
                已完成 = true;
                变化.notify_all();
            } catch (...) { std::terminate(); }
            通知完成();
        }
    }
};

新_自我工作线程类::新_自我工作线程类(
    std::function<void()> 完成通知) noexcept
    : 实现_(new (std::nothrow) 实现(
        std::move(完成通知))) {}

新_自我工作线程类::~新_自我工作线程类() noexcept {
    if (!实现_) return;
    (void)请求停止();
    try {
        std::lock_guard 加入锁(实现_->加入互斥);
        if (实现_->线程.joinable()) {
            if (实现_->线程.get_id() == std::this_thread::get_id()) std::terminate();
            实现_->线程.join();
        }
    } catch (...) { std::terminate(); }
}

新自我工作操作结果 新_自我工作线程类::启动(std::uint64_t 等待毫秒) noexcept {
    if (!实现_) return {新自我工作操作状态::资源失败, 新自我工作生命周期::内部错误};
    try {
        std::lock_guard 加入锁(实现_->加入互斥);
        std::unique_lock 锁(实现_->互斥);
        if (!等待毫秒) return 实现_->操作结果(新自我工作操作状态::入口拒绝);
        if (实现_->创建已尝试) return 实现_->操作结果(
            实现_->已进入 && !实现_->停止 && !实现_->已完成
                ? 新自我工作操作状态::已在运行
                : 新自我工作操作状态::入口拒绝);
        实现_->创建已尝试 = true;
        实现_->生命周期 = 新自我工作生命周期::启动中;
        try { 实现_->线程 = std::thread([p = 实现_.get()] { p->运行(); }); }
        catch (...) {
            实现_->生命周期 = 新自我工作生命周期::启动失败;
            实现_->已完成 = true;
            return 实现_->操作结果(新自我工作操作状态::资源失败);
        }
        if (!实现_->变化.wait_for(锁, 有界时长(等待毫秒), [this] {
            return 实现_->已进入 || 实现_->已完成;
        })) return 实现_->操作结果(新自我工作操作状态::等待超时);
        return 实现_->操作结果(实现_->已完成
            ? 新自我工作操作状态::内部错误
            : 新自我工作操作状态::已完成);
    } catch (...) {
        return {新自我工作操作状态::内部错误, 新自我工作生命周期::内部错误};
    }
}

新自我学习接收结果 新_自我工作线程类::提交学习取材(
    std::shared_ptr<const 新学习取材请求> 请求) noexcept try {
    using S = 新自我工作接收状态;
    if (!实现_ || !请求 || !请求->工作编号 || !请求->上下文) return {};
    std::lock_guard 锁(实现_->互斥);
    if (实现_->停止 || 实现_->已完成) return {S::已停止接收};
    if (!实现_->已进入) return {S::尚未启动};
    if (实现_->活动) {
        const auto& 项 = 实现_->活动->学习;
        if (项 && *项->请求 == *请求) return {S::精确重复, 项->结果};
        if (项 && 项->请求->工作编号 == 请求->工作编号) return {S::身份冲突};
        return {S::已有扫描};
    }
    auto 待办 = std::make_shared<实现::工作项>();
    待办->学习 = std::make_unique<实现::工作项::学习项>();
    待办->学习->请求 = std::move(请求);
    实现_->活动 = 待办;
    实现_->变化.notify_all();
    return {S::已接收, 待办->学习->结果};
} catch (const std::bad_alloc&) { return {新自我工作接收状态::资源失败}; }
catch (...) { return {新自我工作接收状态::内部错误}; }

新自我工作操作状态 新_自我工作线程类::确认学习取材(const 新学习取材请求& 请求) noexcept {
    using S = 新自我工作操作状态;
    if (!实现_ || !请求.工作编号) return S::入口拒绝;
    std::lock_guard 锁(实现_->互斥);
    const auto& 项 = 实现_->活动;
    if (!项) return S::无变化;
    if (!项->学习 || *项->学习->请求 != 请求 || !项->已结束) return S::入口拒绝;
    实现_->活动.reset();
    实现_->变化.notify_all();
    return S::已完成;
}

新自我工作操作结果 新_自我工作线程类::请求停止() noexcept {
    if (!实现_) return {新自我工作操作状态::资源失败, 新自我工作生命周期::内部错误};
    try {
        std::lock_guard 锁(实现_->互斥);
        if (!实现_->创建已尝试) return 实现_->操作结果(新自我工作操作状态::尚未启动);
        if (实现_->停止 || 实现_->已完成) return 实现_->操作结果(新自我工作操作状态::无变化);
        实现_->停止 = true;
        实现_->生命周期 = 新自我工作生命周期::停止中;
        实现_->变化.notify_all();
        return 实现_->操作结果(新自我工作操作状态::已完成);
    } catch (...) { return {新自我工作操作状态::内部错误, 新自我工作生命周期::内部错误}; }
}

新自我工作操作结果 新_自我工作线程类::等待停止(std::uint64_t 等待毫秒) noexcept {
    if (!实现_) return {新自我工作操作状态::资源失败, 新自我工作生命周期::内部错误};
    try {
        std::lock_guard 加入锁(实现_->加入互斥);
        std::unique_lock 锁(实现_->互斥);
        if (!实现_->线程.joinable()) return 实现_->操作结果(
            实现_->已加入 ? 新自我工作操作状态::无变化 : 新自我工作操作状态::尚未启动);
        if (实现_->线程.get_id() == std::this_thread::get_id())
            return 实现_->操作结果(新自我工作操作状态::不能等待自身);
        if (!实现_->变化.wait_for(锁, 有界时长(等待毫秒), [this] { return 实现_->已完成; }))
            return 实现_->操作结果(新自我工作操作状态::等待超时);
        锁.unlock();
        实现_->线程.join();
        锁.lock();
        实现_->已加入 = true;
        return 实现_->操作结果(实现_->生命周期 == 新自我工作生命周期::内部错误
            ? 新自我工作操作状态::内部错误 : 新自我工作操作状态::已完成);
    } catch (...) { return {新自我工作操作状态::内部错误, 新自我工作生命周期::内部错误}; }
}

新自我工作快照 新_自我工作线程类::读取快照() const noexcept {
    新自我工作快照 结果;
    if (!实现_) { 结果.生命周期 = 新自我工作生命周期::内部错误; return 结果; }
    try {
        std::lock_guard 锁(实现_->互斥);
        结果.生命周期 = 实现_->生命周期;
        结果.有学习取材 = 实现_->活动 && 实现_->活动->学习;
        结果.停止已请求 = 实现_->停止;
        结果.线程已完成 = 实现_->已完成;
    } catch (...) { 结果.生命周期 = 新自我工作生命周期::内部错误; }
    return 结果;
}

} // namespace 海中鱼巣
