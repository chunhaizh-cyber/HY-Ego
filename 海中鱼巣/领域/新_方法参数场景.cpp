#include "新_方法参数场景.h"
#include "方法.条件材料.h"
#include "存在.引用材料.h"
#include "../核心/容错检查.h"

#include <utility>
#include <algorithm>
#include <thread>
#include <stdexcept>

namespace 海中鱼巣 {
新本能交互运行接口* 方法参数场景::获取交互运行接口() const noexcept {
    return 用途_==新方法参数场景用途::模拟&&模拟运行_ ? 模拟运行_->获取交互运行接口() : nullptr;
}
新本能需求运行接口* 方法参数场景::获取需求运行接口() const noexcept {
    return 需求运行_ ? 需求运行_.get()
        : 模拟运行_ ? 模拟运行_->获取需求运行接口() : nullptr;
}
新本能字段询问运行接口* 方法参数场景::获取字段询问运行接口() const noexcept {
    if (用途_==新方法参数场景用途::模拟)
        return 模拟运行_ ? 模拟运行_->获取字段询问运行接口() : nullptr;
    return 字段询问运行_.get();
}
新本能词典运行接口* 方法参数场景::获取词典运行接口() const noexcept {
    if (用途_ == 新方法参数场景用途::模拟)
        return 模拟运行_ ? 模拟运行_->获取词典运行接口() : nullptr;
    return 用途_ == 新方法参数场景用途::执行 ? 词典运行_.get() : nullptr;
}
新本能词条归类运行接口* 方法参数场景::获取词条归类运行接口() const noexcept {
    if (用途_ == 新方法参数场景用途::模拟)
        return 模拟运行_ ? 模拟运行_->获取词条归类运行接口() : nullptr;
    return 用途_ == 新方法参数场景用途::执行 ? 词条归类运行_.get() : nullptr;
}
新本能语言分界运行接口* 方法参数场景::获取语言分界运行接口() const noexcept {
    return 用途_ == 新方法参数场景用途::模拟 && 模拟运行_ ? 模拟运行_->获取语言分界运行接口() : nullptr;
}
std::optional<基础数据::稳定码> 方法参数场景::执行分支节点() const noexcept { return 执行分支节点_; }

基础数据::稳定码 方法参数场景::方法节点() const noexcept {
    return 方法节点_;
}

新方法参数场景用途 方法参数场景::用途() const noexcept {
    return 用途_;
}

const std::optional<新任务贡献治理参数>& 方法参数场景::读取任务贡献治理参数() const noexcept {
    return 任务贡献治理参数_;
}

bool 方法参数场景::使用治理对象读取接口(const 新内部治理对象读取接口& 读取) const noexcept {
    return 治理对象读取_ == &读取;
}


const std::vector<新方法参数角色绑定>&
方法参数场景::全部角色绑定() const noexcept {
    return 角色绑定组_;
}

const 新方法参数角色绑定* 方法参数场景::查询角色(
    基础数据::稳定码 参数角色节点) const noexcept {
    for (const auto& 绑定 : 角色绑定组_) {
        if (!绑定.有序引用 && 绑定.参数角色节点 == 参数角色节点) return &绑定;
    }
    return nullptr;
}

const 新方法有序参数引用* 方法参数场景::查询参数(std::uint32_t 序号) const noexcept {
    if (序号 == 0 || 序号 > 角色绑定组_.size()) return nullptr;
    const auto& 绑定 = 角色绑定组_[序号 - 1];
    return 绑定.有序引用 ? &*绑定.有序引用 : nullptr;
}

} // namespace 海中鱼巣

namespace 海中鱼巣 {
新方法模拟运行接口* 方法参数场景::获取模拟运行接口() const noexcept {
    return 用途_==新方法参数场景用途::模拟 && 模拟运行_
        && 模拟运行_->核验模拟参数(方法节点_,角色绑定组_) ? 模拟运行_.get() : nullptr;
}
}
