#pragma once
#include "结构.定键取证.h"

namespace 海中鱼巣 {
class 重构_概念类;
enum class 重构_先天形状 { 基础, 特征类型, 结构, 成员组, 约束 };
enum class 重构_定义角色 { 项目, 内容, 收窄项目, 收窄范围, 路径首, 路径末, 约束, 成员, 引用参数, 引用域 };
struct 重构_先天定义 {
    基础数据::稳定码 身份{}, 上位{};
    重构_先天形状 形状{};
    // 基础及约束为原语后接整数参数。成员为最少、有序、全部。标量FT为下上界。
    std::vector<std::int64_t> 参数;
    std::map<重构_定义角色,std::vector<基础数据::稳定码>> 引用;
    bool 需求全域{};
    bool operator==(const 重构_先天定义&) const = default;
};
enum class 重构_参数定义组 { 分界材料, 词典归类, 方向名称 };
enum class 重构_需求范围 : int { 根=1, 被认知需求=208, 补问需求=233 };
struct 重构_先天图结果 : 重构_结构回执 {
    std::map<int,重构_先天定义> 定义;
    // 只在核过的需求结构投影内定位。根与值/方向分支的同名或重复身份一律拒绝。
    struct 栏据 { int 槽{},父{}; 基础数据::稳定码 范围{}; };
    std::optional<栏据> 定位需求栏(基础数据::稳定码) const;
    // 仅受保护读取成功时交付。调用方限同库同次并入。
    基础数据::变化组 保护;
};
enum class 重构_独立领域 : int {
    消息连接=514, 引用内容需求, 词条, 词典材料, 语言分界材料, 待学习方法, 关系定义, 表达模式
};
class 重构_先天概念类 final {
    friend class 重构_特征概念类;
    friend class 重构_需求类;
    friend class 重构_名称初始化;
    static 重构_先天图结果 核命名字段(重构_概念类&,基础数据::稳定码) noexcept;
    bool 同库(const 新_基础数据集&) const noexcept;
    static 重构_先天图结果 核基础引用域(重构_概念类&,int,bool 建立=false) noexcept;
    static 重构_先天图结果 核独立范围(重构_概念类&,重构_独立领域) noexcept;
    friend class 重构_词条范围类;
    friend class 重构_方法类;
    friend class 重构_方法登记;
    friend class 内部治理先天因果初始化服务;
    重构_先天图结果 补全范围(新_基础数据集&) const noexcept;
    重构_先天图结果 核词条域(新_基础数据集&,基础数据::稳定码) const noexcept;
    重构_概念类& 概念_;
    std::vector<基础数据::稳定码> 键_;
    重构_先天图结果 办(bool,int,基础数据::稳定码,bool 补问=false,bool 范围=false,bool 字段组=false) const noexcept;
public:
    explicit 重构_先天概念类(重构_概念类& 本) noexcept : 概念_(本) {}
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_先天图结果 正式概念身份范围(bool 建立=false) const noexcept {
        return 核基础引用域(概念_,406,建立);
    }
    重构_先天图结果 独立范围(重构_独立领域 域,bool 建立=false) const noexcept;
    重构_先天图结果 读取需求字段组() const noexcept { return 办(false,1,{},false,true,true); }
    重构_先天图结果 读取根目标定义() const noexcept { return 办(false,204,{},false,true); }
    重构_先天图结果 读取需求范围(重构_需求范围,基础数据::稳定码 指定={}) const noexcept;
    重构_先天图结果 参数定义组(重构_参数定义组,bool 建立=false) const noexcept;
    重构_先天图结果 引用内容组(bool 建立=false) const noexcept { return 办(建立,0,{},true); }
    重构_先天图结果 建立或取得消息连接范围() const noexcept { return 办(true,514,{}); }
    重构_先天图结果 建立或取得() const noexcept { return 办(true,0,{}); }
    重构_先天图结果 读取() const noexcept { return 办(false,0,{}); }
    重构_先天图结果 读取(int 槽,基础数据::稳定码 码) const noexcept;
};
}
