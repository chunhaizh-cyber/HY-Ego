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
class 因果任务筹办服务 final : public 新因果筹办读取接口 {
public:
    static 重构_结构回执 读取来源链据(const 重构_来源规则族&,重构_来源链据&) noexcept;
    // 普通装配时一次发布，启动后只读。中间结果由数据定义，边界事实与手段需有消费者。
    void 登记先天促进知识(const std::string&);
    std::vector<新促进路径> 反查促进路径(const std::string& 目标) const;
    因果任务筹办服务(const 因果反向查询服务&, const 新_因果类&,
        const 新_方法类&, const 概念_动态类&, const 概念_二次特征类&,
        const 概念_特征类&, const 新_特征值类&) noexcept;
    std::vector<新先天因果信息> 读取先天结果规则(稳定编码) const override;
    // 只返回目标的直接条件→结果候选。图覆盖、时序证明、方法可用及执行结果分别成立。
    struct 变化反查 {
        enum class 进度 { 材料不足, 关联待核条件, 已反查, 前提变化, 读取失败, 资源失败 };
        进度 状态 = 进度::材料不足;
        std::vector<稳定编码> 关联配对;
        std::vector<新因果变化端点> 候选;
        bool 有未定向分支 = false;
    };
    变化反查 查询变化候选(稳定编码 变化) const;
    新因果筹办读回 逆推(const 新因果筹办请求&,const 新_状态类&) const override;
    // 只组织有依据的顺序，不登记、不执行。时序按具体因果定位。
    static void 组织组合候选(新因果筹办读回&,const std::vector<新因果发生时序>&);
    新来源前驱元数据读取结果 读取服务取得来源前驱元数据(
        const 新服务取得来源前驱配置&) const override;
    新来源前驱规则读取结果 读取来源前驱规则保护(稳定编码) const override;
    新来源前驱规则查询结果 查询来源前驱规则保护(
        稳定编码 服务任务类型,新来源前驱关系结果) const override;
private:
    struct 促进边 {std::string 前提; std::set<std::string> 条件;};
    std::map<std::string,std::vector<促进边>> 促进前驱_;
    变化反查 筛选变化分支(const 反向因果查询结果&,稳定编码 类型,bool 增加,
        std::optional<稳定编码> 前域) const;
    新派生关系筹办读回 逆推派生源关系(const 新因果筹办请求&) const;
    新来源前驱路径读回 逆推服务取得来源前驱(const 新因果筹办请求&) const;
    const 因果反向查询服务& 反查_;
    const 新_因果类& 因果_;
    const 新_方法类& 方法_;
    const 概念_动态类& 动作概念_;
    const 概念_二次特征类& 二次概念_;
    const 概念_特征类& 特征概念_;
    const 新_特征值类& 特征值_;
};
} // namespace 海中鱼巣
