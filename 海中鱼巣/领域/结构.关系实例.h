#pragma once
#include "结构.关系概念.h"
#include "结构.解析.h"
#include "结构.动态.h"

namespace 海中鱼巣 {
enum class 重构_表达用途 { 陈述, 疑问, 祈使, 招呼 };
struct 重构_明确未知 {};
struct 重构_待求 { 基础数据::稳定码 指代实例; };
struct 重构_受限变量 { std::int64_t 局部号; 基础数据::稳定码 限制域; };
using 重构_指称值 = std::variant<重构_存在身份, 重构_场景身份, 重构_特征身份, 重构_状态身份,
    重构_概念身份, 重构_明确未知, 重构_待求, 重构_受限变量, 重构_动态身份>;
struct 重构_出现绑定 {
    std::int64_t 位置;
    重构_关系参数位 角色;
    重构_关系参数类 类型;
    重构_指称值 指称;
    std::vector<重构_句界> 原文范围;
};
struct 重构_本次定义实例 {
    重构_关系定义身份 定义;
    重构_自然句身份 句;
    重构_材料身份 原文;
    基础数据::稳定码 解析, 子句, 语言出现, 语言场景, 来源;
    std::int64_t 出现号;
    重构_表达用途 用途;
    std::vector<基础数据::稳定码> 所用知识;
    std::vector<重构_句界> 原文范围;
    std::vector<重构_出现绑定> 绑定;
};
enum class 重构_采用分流 { 唯一, 多义, 缺规则, 部分理解 };
struct 重构_直接采用 {
    基础数据::稳定码 采用{},根{},模式{};
    std::array<基础数据::稳定码,2> 词出现{};
    重构_本次定义实例 实例{};
};
struct 重构_采用读回 : 重构_结构回执 {
    std::optional<重构_采用分流> 结果;
    std::optional<重构_直接采用> 信息;
};
struct 重构_需要陈述 {
    基础数据::稳定码 场景{},采用{},语言出现{},态度{},内容{},持有者指代{};
    bool operator==(const 重构_需要陈述&) const = default;
};
struct 重构_陈述回执 : 重构_结构回执 { std::optional<重构_需要陈述> 信息; };
struct 重构_疑问材料 {
    基础数据::稳定码 执行{},组织{},句型{},模式{},语种{},双方{},问方{},答方{},采用{},原句{},名称{},基础疑问{};
    基础数据::稳定码 关系{},宿主{},宿主域{},项型{},值域{};
    std::int64_t 待求{};
    std::string 正文;
    bool operator==(const 重构_疑问材料&) const = default;
};
struct 重构_疑问出现 {
    基础数据::稳定码 场景{},表达{},内容{},正文键{};
    重构_疑问材料 材料;
};
class 重构_关系实例类 final {
    friend class 字段询问语言服务;
    bool 本问出现(基础数据::稳定码,const 重构_疑问材料*,重构_疑问出现&,基础数据::变化组&,重构_结构回执&) const;
    friend class 接收需求认知服务;
    friend class 重构_词序取材;
    新_基础数据集& 库() const noexcept {return 解析_.库_;}
    struct 重构_陈述核签 {
        const 重构_解析信息& 解析;
        基础数据::稳定码 原角色,说话者,语境,说话者规则,模式,句型,内容定义,目标,类型,单位;
        std::optional<std::int64_t> 原数;
        std::array<基础数据::稳定码,4> 选名;
        struct 词段 { std::size_t 首,末; };
        std::vector<词段> 逻辑;
    };
    std::array<基础数据::稳定码,62> 键_{};
    friend class 重构_世界树引用组合;
    using 出现位置=std::array<基础数据::本片位置,5>;
    bool 定位陈述(const 重构_陈述核签&,基础数据::变化组&,bool,重构_需要陈述&,bool&,重构_结构回执&) const;
    bool 准备出现(const 重构_陈述核签&,基础数据::变化组&,bool,重构_需要陈述&,出现位置&,
        基础数据::端点&,基础数据::稳定码&,重构_结构回执&) const;
    bool 核写陈述(const 重构_陈述核签&,基础数据::变化组&,bool,重构_需要陈述&,const 出现位置&,
        基础数据::端点,重构_结构回执&) const;
    bool 核指代词(bool,基础数据::端点,基础数据::稳定码,基础数据::变化组&,重构_结构回执&) const;
    bool 就绪_{};
    using 模式依据=std::map<基础数据::稳定码,const 重构_基础定义*>;
    重构_结构回执 核布局材料(const 重构_本次定义实例&,const 重构_基础定义&,
        const 重构_解析信息*,基础数据::变化组*) const noexcept;
    重构_采用读回 读直接采用(const 模式依据&,基础数据::稳定码 原角色,
        const 重构_自然句信息&,const 重构_解析信息&,std::string_view,基础数据::变化组&) const noexcept;
    const 重构_关系概念类& 关系_;
    const 重构_解析类& 解析_;
public:
    重构_关系实例类(const 重构_关系概念类& 关系, const 重构_解析类& 解析) noexcept
        : 关系_(关系), 解析_(解析) {}
    重构_结构回执 初始化(重构_引导方式) noexcept;
    // 布局核验本身不证明采用。
    重构_结构回执 核绑定布局(const 重构_签发服务&, const 重构_本次定义实例&) const noexcept;
};
} // namespace 海中鱼巣
