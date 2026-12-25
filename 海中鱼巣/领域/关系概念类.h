#pragma once
#include "关系概念.数据.h"
#include <string_view>

#include <mutex>

namespace 海中鱼巣 {

class 新_语言类;
class 新_词类;
class 新_存在类;
class 新_特征类;
struct 存在关系维护结果 final {
    struct 类型见证 final {
        稳定编码 特征, 类型根;
        统一关系状态 取值状态 = 统一关系状态::未绑定;
    };
    统一关系状态 状态 = 统一关系状态::依赖未就绪;
    std::optional<稳定编码> 专属;
    统一关系登记结果 登记;
    std::vector<类型见证> 见证;
};


struct 正式隔离内存关系夹具;

// 世界树关系概念登记：挂在自然语言组织根下（与概念名称关系根并列），非第五世界根。
class 关系概念类 final {
public:
    关系概念类() = default;
    存在关系维护结果 维护已发表存在(const 新_存在类&, const 新_特征类&,
        稳定编码 存在, std::optional<稳定编码> 本次特征) const noexcept;

    关系概念读取结果 按种子键读取(const std::string& 稳定种子键) const noexcept;
    关系概念读取结果 按节点读取(稳定编码 节点) const noexcept;
    关系概念列表结果 列出全部() const noexcept;




    统一关系定义读取 读取关系定义(稳定编码) const noexcept;
    // 普通内存装配在语言所有者已初始化的正式组织根下登记这组定义。
    统一关系登记结果 登记首批特征取值定义(稳定编码 组织根) const noexcept;
    统一关系登记结果 读取首批特征取值身份() const noexcept;
    统一关系登记结果 登记存在直接组成关系定义(稳定编码 组织根) const noexcept;
    统一关系登记结果 登记语言问题实际答复关系定义(稳定编码 组织根) const noexcept;
    统一关系定义读取 读取语言问题实际答复关系定义() const noexcept;

    // 普通内存初始化；由同一关系所有者完成定义登记和独立读回。
    统一关系状态 初始化底册关系定义(稳定编码 组织根) const noexcept;
    统一关系定义读取 按底册编号读取关系定义(std::string_view 底册编号) const noexcept;
    统一关系状态 初始化底册先天句型(稳定编码 组织根) const noexcept;
    先天关系句型读取结果 读取先天句型组(稳定编码 关系) const noexcept;

private:
    friend struct 正式隔离内存关系夹具;
    friend class 新_学习类;
    统一关系登记结果 登记学习组合(const 统一关系定义&,const std::vector<基础联合节点快照>&) const noexcept;
    统一关系登记结果 登记定义内部(稳定编码,const 统一关系定义&,std::optional<std::string_view>,
        const std::vector<基础联合节点快照>* = nullptr) const noexcept;

    // 仅供独占进程的隔离夹具登记验证用关系。
    统一关系登记结果 登记隔离关系定义(
        稳定编码 组织根, const 统一关系定义&,
        std::optional<std::string_view> 自键) const noexcept;

    inline static std::recursive_mutex 互斥_;
    bool 已初始化_ = false;
};

} // namespace 海中鱼巣
