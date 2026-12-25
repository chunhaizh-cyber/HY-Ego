#pragma once
#include <map>
#include <stop_token>
#include <mutex>
#include <string>
#include "模拟学习.服务.h"
#include "../领域/方法问题反馈.数据.h"
#include "../领域/新_方法公共类型.h"

namespace 海中鱼巣 {
class 接收需求认知服务;
class 新_方法类;
class 新_世界树类;
class 新_任务类;
class 新_语言类;
class 新_需求类;
class 新学习查找回执;
struct 新任务候选方法材料;
enum class 新学习激活读取状态 : std::uint8_t;
class 新_存在类;
class 概念_特征类;
class 新_特征值类;
class 概念_存在类;

// TRIAL-LEARNING-DIRECT：待处理可重试，其余为处理已结束。
enum class 新方法问题处理状态 : std::uint8_t {
    待处理 = 1, 已发布, 前提已变化, 缺口, 逻辑错误, 当前无需发布
};
struct 新方法问题学习收集结果 final {
    新方法问题学习消息 消息;
    bool 材料完整 = false;
    新方法问题处理状态 处理状态 = 新方法问题处理状态::待处理;
    std::wstring 处理原因;
};

// TRIAL-LEARNING-DIRECT §3：导出“实际条件→实际结果”候选；写回值不是参数实参时在结果类型下取得实际存在的值域概念。
enum class 新尝试补全导出种类 : std::uint8_t { 候选 = 1, 缺口, 逻辑错误, 当前无需发布 };
struct 新尝试补全导出结果 final {
    新尝试补全导出种类 种类 = 新尝试补全导出种类::缺口;
    std::optional<新尝试补全候选> 候选;
    std::wstring 原因;
};
struct 新尝试补全概念服务 final {
    const 新_存在类& 存在;
    概念_特征类& 特征概念;
    const 新_特征值类& 特征值;
    概念_存在类& 存在概念;
};
新尝试补全导出结果 形成尝试补全候选(const 新方法问题反馈材料& 材料,
    const 新方法信息& 当前方法, const 新_方法类& 方法读取, const 新尝试补全概念服务& 概念);

struct 新接收认知来源键;
enum class 新动作表达方式 : std::uint8_t;
struct 方法描述动作 final {
    std::int64_t 内容编号{};
    稳定编码 操作,主体,目标;
    新动作表达方式 方式{};
    friend bool operator==(const 方法描述动作&,const 方法描述动作&)=default;
};
class 新_学习类;
struct 新学习队列结果;
enum class 新语言知识参数角色 : std::uint8_t;
struct 待验证方法描述 final {
    新语言知识参数角色 说明角色{};
    稳定编码 节点,原消息,含义,说明者;
    方法描述动作 预期;
    std::optional<std::int64_t> 适用前件; // 原含义中的明示前件。缺失只表示未说明。
    std::vector<方法描述动作> 步骤;
    friend bool operator==(const 待验证方法描述&,const 待验证方法描述&)=default;
};
// 尝试执行的空结果配对仍按 TRIAL-LEARNING-DIRECT 由执行材料形成候选。
class 方法问题学习服务 final {
public:
    方法问题学习服务(新_方法类&, const 新_存在类&, 概念_特征类&, const 新_特征值类&, 概念_存在类&) noexcept;
    void 学习关系说明(接收需求认知服务&,稳定编码,const 新接收认知来源键&,稳定编码,std::stop_token);
    std::optional<待验证方法描述> 学习语言方法(新_世界树类&,稳定编码 自我,const 新接收认知来源键&,稳定编码 含义);
    std::optional<待验证方法描述> 读取语言方法(新_世界树类&,稳定编码 自我,稳定编码 节点) const;
    void 交接过程授课(新_世界树类&,const 新接收认知来源键&,稳定编码,新_学习类&,
        const 新学习队列结果&,稳定编码,std::stop_token) const;
    void 交接教学来源(新_世界树类&,const 待验证方法描述&,新_学习类&,
        const 新学习队列结果&,稳定编码 所求类型,std::stop_token) const;
    // 同方案后续补充保留各自出处，条件仅在各自的原含义内有效。
    std::vector<待验证方法描述> 读取同方案说明(新_世界树类&,稳定编码 自我,稳定编码 原节点) const;
    static std::optional<稳定编码> 读取整体学习范围(const 新任务候选方法材料&,稳定编码,
        const 新_方法类&,const 新_语言类&);
    新学习激活读取状态 反推组合(const 新学习查找回执&,新_世界树类&,新_任务类&,新_需求类&,std::stop_token);
    新学习结束通知 学习(const 新方法问题学习消息&,
        const std::function<bool()>& 停止检查 = {});
    std::optional<新方法问题学习收集结果> 读取收集结果(
        稳定编码 执行实例节点) const noexcept;
private:
    std::pair<新方法问题处理状态, std::wstring> 处理尝试补全(
        const 新方法问题学习消息&, const 新方法问题反馈材料&);
    新_方法类& 方法_;
    新尝试补全概念服务 概念_;
    mutable std::mutex 互斥_;
    std::map<稳定编码, 新方法问题学习收集结果> 收集组_;
};
}
