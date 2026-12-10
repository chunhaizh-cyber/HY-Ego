#include "单位节点类.h"


#include <array>
#include <mutex>

namespace 海中鱼巣 {
namespace {

constexpr std::array<std::string_view, 2> 先天单位标记{
    "HY-Ego/7160/毫米单位/v1", "HY-Ego/7160/摄氏度单位/v1"};
std::mutex 单位互斥;
先天单位节点集合 冷建先天单位;

bool 先天单位仍存在(const 先天单位节点集合& 单位) noexcept {
    return 有效(单位.毫米) && 有效(单位.摄氏度)
        && 全局基础数据集.查询节点(单位.毫米) && 全局基础数据集.查询节点(单位.摄氏度);
}

}

bool 单位节点类::初始化() noexcept {
    try {
        std::lock_guard 锁(单位互斥);
        const auto 建立 = [](稳定编码& 节点) {
            if (!有效(节点)) 节点 = 全局基础数据集.新建节点();
            return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
        };
        if (!建立(冷建先天单位.毫米) || !建立(冷建先天单位.摄氏度)) return false;
        const std::array 定义组{
            基础自键定义{先天单位标记[0], 冷建先天单位.毫米},
            基础自键定义{先天单位标记[1], 冷建先天单位.摄氏度}};
        if (发表基础结构自键(全局基础数据集, 定义组) != 基础结构操作状态::已完成) return false;
        先天单位_ = 冷建先天单位;
        return true;
    } catch (...) {
        return false;
    }
}

std::optional<先天单位节点集合> 单位节点类::获取先天单位() const noexcept {
    std::lock_guard 锁(单位互斥);
    return 先天单位仍存在(先天单位_) ? std::optional{先天单位_} : std::nullopt;
}

}
