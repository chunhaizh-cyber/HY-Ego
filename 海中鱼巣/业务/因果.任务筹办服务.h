#pragma once
#include <map>
#include <array>
#include "../核心/新_基础数据集.服务.h"
#include "因果.反向查询服务.h"
#include "../领域/因果筹办.只读合同.h"

namespace 海中鱼巣 {
class 新_方法类;
struct 重构_来源规则族;
struct 重构_结构回执;
struct 重构_来源链据 {
    using 码=基础数据::稳定码;
    码 主体需求关系{},对象需求类型{},投影关系{},服务集合类型{};
    std::array<码,4> 规则{};
    bool operator==(const 重构_来源链据&) const = default;
};
class 因果任务筹办服务 final {
public:
    static 重构_结构回执 读取来源链据(const 重构_来源规则族&,重构_来源链据&) noexcept;
    // 普通装配时一次发布，启动后只读。中间结果由数据定义，边界事实与手段需有消费者。
    void 登记先天促进知识(const std::string&);
    std::vector<新促进路径> 反查促进路径(const std::string& 目标) const;
    // 只组织有依据的顺序，不登记、不执行。时序按具体因果定位。
    static void 组织组合候选(新因果筹办读回&,const std::vector<新因果发生时序>&);
private:
    struct 促进边 {std::string 前提; std::set<std::string> 条件;};
    std::map<std::string,std::vector<促进边>> 促进前驱_;
};
} // namespace 海中鱼巣
