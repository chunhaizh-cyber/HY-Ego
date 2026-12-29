#pragma once

#include "新_基础数据集.页树.h"
#include <chrono>
#include <condition_variable>
#include <list>
#include <mutex>
#include <thread>
#include <set>

namespace 海中鱼巣::基础数据 {
struct 生效记录 {
    稳定码 序, 排他界, 已存, 检查界;
    帧位 清单, 尾;
    校验值 前序{};
    bool 已核收{};
    稳定码 入口;
};
struct 待存组 {
    根引 根;
    std::vector<页引> 退出;
    字节串 变化;
    std::uint64_t 字节{};
    std::chrono::steady_clock::time_point 排入;
    HY_L1_OBS(观测::数 观入时{}, 观序{};)
};
class 存储器;
struct 占额 {
    std::list<待存组> 暂放;
    存储器* 所属{};
    std::chrono::steady_clock::duration 余等{std::chrono::milliseconds(100)};
    bool 已交{};
    ~占额();
};

class 存储器 final {
    friend class 发布器;
    friend struct 占额;
    介质 盘;
    页树& 树;
    std::atomic_bool& 停门;
    生效记录 生效;
    稳定码 原入口; // 启动时从已核实的恢复终点固定，工作者不改写。
    稳定码 上槽检查界;
    根引 最近; // 只在启动工作者前初始化，随后由该工作者维护
    std::map<稳定码, std::weak_ptr<const 树根>> 在途根;
    稳定码 检查位置;
    校验值 当前摘要{};
    unsigned 当前槽 = 1;
    std::uint64_t 字节限{}, 组限{}, 占字节{}, 占组{}, 未入点{};
    std::mutex 队门;
    std::condition_variable 通知, 完成;
    std::list<待存组> 待写;
#ifdef HY_EGO_DEBUG_LOG_L1_COST
    // 入列序只联系同一实例的前台与工作者。计数与队列同门，不进入持久格式。
    观测::账* 观账{观测::现 ? 观测::现->归属 : nullptr};
    观测::数 观尾{}, 观字节{}, 观净{};
    void 记入列() noexcept;
#endif
    std::list<const 占额*> 等额;
    稳定码 预留目标, 已预留, 连续, 已检查;
    std::multiset<稳定码> 屏障;
    std::map<稳定码, 根引> 待检查;
    稳定码 待核入口;
    bool 已核收{}, 收工{}, 压力{}, 回收受阻{};
    结论 故障{};
    std::thread 工作者;
    void 推进存储() noexcept;
    void 切换生效记录(生效记录 下一);
    void 写检查点(const 根引& 根, const 帧位& 尾, const 帧位& 顶, const 帧位& 值顶);
    void 打开与重建(const 打开请求& 输入);
public:
    存储器(页树& 树, std::atomic_bool& 停, const 打开请求& 输入);
    ~存储器();
    稳定码 起号() const;
    稳定码 入口码() const;
    bool 已引导() const;
    void 预留号段(const 稳定码& 界);
    void 保留队列额度(占额& 票, const 根引& 根, std::span<const 改动> 项);
    void 推进存储(占额& 票);
    bool 等待保存(const 稳定码& 目标, std::optional<std::uint64_t> 毫秒);
    void 写检查点(const 根引& 固定根);
    void 核收与收尾(bool 核收, const 稳定码& 入口 = {});
};
}
