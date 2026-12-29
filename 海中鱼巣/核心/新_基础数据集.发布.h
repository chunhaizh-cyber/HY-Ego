#pragma once

#include "新_基础数据集.页树.h"
#include <condition_variable>
#include <list>
#include <mutex>
#include <set>

namespace 海中鱼巣::基础数据 {
class 存储器;
struct 提交准备;
struct 保护令;
struct 重办序;
struct 占额;
struct 资源 {
    std::uint8_t 序{};
    稳定码 首, 次, 码;
    std::uint64_t 等值桶{}; // 只用于同键的等值范围竞争，不是记录或槽位身份
    auto operator<=>(const 资源&) const = default;
};
using 保护集 = std::map<资源, bool>;
using 片列 = std::vector<const 变化组*>;

class 发布器 final {
    friend struct 保护令;
    friend struct 重办序;
    页树& 树;
    存储器* 存储;
    std::mutex 登记门;
    std::condition_variable 可办;
    std::list<const 保护集*> 办理中;
    std::list<const 重办序*> 排队;
    std::mutex 号锁;
    稳定码 下号;
    std::atomic_bool& 停门;
    std::shared_ptr<const void> 归属 = std::make_shared<int>(0);

    static void 计划资源(提交准备& 组);
    bool 取得保护(保护令& 令, const 重办序& 序);
    bool 复核及发号(const 提交准备& 组);
    static 提交准备 准备变化组(const 根引& 根, const 片列& 片, const 稳定码& 始);
    bool 切换当前根已加锁(提交准备& 组, 占额* 额度);
public:
    发布器(页树& 基底, 存储器* 存储, 稳定码 起点, std::atomic_bool& 停);
    片段 校验片段(const 变化组& 输入) const;
    发布结果 办理发布(const 发布请求& 输入, bool 引导, const 稳定码& 入口 = {});
};
}
