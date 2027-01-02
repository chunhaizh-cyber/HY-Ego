#pragma once
#include "结构.不可变材料.h"
#include <variant>

namespace 海中鱼巣 {
inline constexpr const char* 重构_表达需求类型键="HY-Ego/7240/表达需求类型/v1";
struct 重构_语言身份 { 基础数据::稳定码 编码; };
struct 重构_语言信息 {
    重构_语言身份 身份;
    基础数据::稳定码 归属边, 组织根;
    std::string 登记键;
    重构_材料身份 登记出处;
    std::int64_t 创建UTC纳秒;
};
struct 重构_语言结果 : 重构_结构回执 { std::optional<重构_语言信息> 信息; };

struct 重构_先天来源身份 {
    基础数据::稳定码 编码;
    bool operator==(const 重构_先天来源身份&) const = default;
};
struct 重构_先天来源结果 : 重构_结构回执 { std::optional<重构_先天来源身份> 身份; };

// 原语言所有者已独读的本次成文。没有语义生成和正式关系读据时不能由外部填造。
class 重构_出站语言取材 final {
    friend class 字段询问语言服务;
    friend class 重构_语言类;
    friend class 接收需求认知服务;
    friend class 字段询问本能运行服务;
    using 码 = 基础数据::稳定码;
    explicit 重构_出站语言取材(新_基础数据集& 库) noexcept : 原库(&库) {}
    新_基础数据集* 原库;
    重构_语言身份 语言{};
    码 语言场景{}, 来源{}, 具体表达{}, 所用组织知识{}, 关系实例树{}, 所用回答句式{};
    码 交互场景{}, 窗口{}, 交互者{}, 关联问题{}, 表达需求{}, 答复原消息{};
    码 正文字段{};
    std::string 候选话语原文;
    std::vector<基础数据::必要前提> 原始读据;
};

// 原交往对象按正式成文参数保留全码。路径按原顺序，不据词面生成正文。
struct 重构_交往内容 {
    基础数据::稳定码 原任务{},触发需求{},内部场景{},原角色{},说话者{},受话者{};
    基础数据::稳定码 语言{},窗口副本{},第三方指代概念{},选用指代名称关系{};
    std::int64_t 种类{};
    std::vector<std::string> 促进依据;
    bool operator==(const 重构_交往内容&) const = default;
};
// 仅本次签发时交原外设 M 核验，不驻留于内部 E。
struct 重构_交往表达 : 重构_交往内容 {
    基础数据::稳定码 原消息{};
};
struct 重构_表达结果 : 重构_结构回执 {
    基础数据::稳定码 需求{};
    std::optional<重构_交往内容> 信息;
};
struct 重构_枚举词义 {
    基础数据::稳定码 身份{},词{},范围{};
    std::int64_t 成员{};
    std::string 出处;
    bool operator==(const 重构_枚举词义&) const = default;
};
struct 重构_枚举词义结果 : 重构_结构回执 {
    std::optional<std::vector<重构_枚举词义>> 项;
};
// 7232 询问原意。引用实际采用和原窗双方；设备、传输号及措辞不参与同问判断。
struct 重构_本问 {
    using 码=基础数据::稳定码;
    码 原任务{},补问{},原需求{},字段{},范围{},询问者{},受询者{},双方{},内场{},采用{},语言{},宿主范围{};
    // 整条确认在原 E 中固定实际三栏答据；不以 D 当前值反造发送时内容。
    struct 内容版本 {
        码 主体{},目标{},类型{},形式答据{},域答据{},比较答据{},域{},比较{},固定算法{},单位{};
        bool operator==(const 内容版本&) const=default;
    };
    std::optional<内容版本> 重述;
    bool operator==(const 重构_本问&) const = default;
};
// 服务陈述与询问互斥。原事项经采用 U 追溯，不向外设建立直接引用。
struct 重构_服务陈述 {
    using 码=基础数据::稳定码;
    码 原需求{},原任务{},服务需求{},发生{},空候选{},缺失头{},说话者{},受话者{},双方{},内场{},采用{},语言{};
    bool operator==(const 重构_服务陈述&) const=default;
};
using 重构_表达来源=std::variant<std::monostate,重构_本问,重构_交往内容,重构_服务陈述>;
struct 重构_递归词段 {
    基础数据::稳定码 主动作,根材料,父,语言,父消息;
    std::int64_t 行号{},行首{},起{},止{};
    std::string 词面;
};
class 重构_语言类 final {
    friend class 词典本能运行服务;
    std::array<基础数据::稳定码,12> 递归键_{};
    bool 办递归来源(const 重构_递归词段&,基础数据::稳定码&,基础数据::变化组&,重构_结构回执&,bool) const;
    std::array<基础数据::稳定码,12> 问键_{};
    std::array<基础数据::稳定码,10> 版本键_{};
    bool 按表达取源(基础数据::稳定码,重构_表达来源&,基础数据::变化组&,重构_结构回执&) const;
    std::array<基础数据::稳定码,12> 述键_{};
    friend class 新_自我线程类;
    bool 办服务陈述(const 重构_服务陈述&,基础数据::稳定码&,基础数据::变化组&,重构_结构回执&,bool) const;
    bool 查本问(const 重构_本问&,基础数据::稳定码&,基础数据::变化组&,重构_结构回执&) const;
    bool 参加本问(const 重构_本问&,基础数据::本片位置&,基础数据::变化组&,重构_结构回执&) const;
    std::array<基础数据::稳定码,5> 词义键_{};
    重构_枚举词义结果 办枚举义(const class 重构_词条类&,const class 重构_先天概念类&,
        重构_语言身份,基础数据::稳定码 词,int 域槽,基础数据::稳定码 范围,
        const 重构_枚举词义*,基础数据::变化组*) const noexcept;
    friend class 字段询问语言服务;
    friend class 重构_任务承接;
    std::array<基础数据::稳定码,14> 表达键_{};
    重构_表达结果 办交往(基础数据::稳定码,const 重构_交往内容*,基础数据::变化组&) const noexcept;
    friend class 接收需求认知服务;
    friend class 字段询问本能运行服务;
    重构_结构回执 核交出站(const 重构_出站语言取材&, const struct 重构_外设窗口&,
        基础数据::变化组&) const noexcept;
    friend class 重构_指代初始化;
    friend class 重构_名称初始化;
    friend class 重构_名称类;
    重构_先天来源结果 收取先天来源(重构_语言身份,const 重构_条文&,bool,
        基础数据::变化组* = nullptr) const noexcept;
    friend class 重构_表达模式类;
    friend class 重构_文章类;
    基础数据::读取项 登记键范围(基础数据::稳定码) const;
    bool 核语种类型(const std::vector<基础数据::命中>&,基础数据::稳定码,基础数据::稳定码,重构_结构回执&) const;
    bool 核登记键(const std::vector<基础数据::命中>&,基础数据::稳定码,std::string_view,重构_结构回执&) const;
    friend class 重构_语法类;
    friend class 重构_句型类;
    friend class 重构_表达组织类;
    friend class 重构_表达初始化;
    friend class 重构_语法初始化;
    基础数据::稳定码 组织范围(std::int64_t,基础数据::读取项,基础数据::读取请求&) const;
    bool 核组织范围(const 基础数据::读取结果&,重构_结构回执&) const;
    friend class 重构_关系概念类;
    新_基础数据集& 库_;
    const 重构_不可变材料类& 材料_;
    std::array<基础数据::稳定码, 9> 键_{};
    bool 就绪_ = false, 首建_ = false;
    重构_语言结果 登记(std::string_view, bool) const noexcept;
public:
    重构_语言类(新_基础数据集& 库, const 重构_不可变材料类& 材料) noexcept : 库_(库), 材料_(材料) {}
    重构_语言类(const 重构_语言类&) = delete;
    重构_语言类& operator=(const 重构_语言类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_语言结果 建立或取得语言(std::string_view 登记键) noexcept;
    重构_语言结果 按登记键查询(std::string_view 登记键) const noexcept;
    重构_语言结果 获取语言(重构_语言身份) const noexcept;
    重构_表达结果 读取交往表达(基础数据::稳定码) const noexcept;
};
} // namespace 海中鱼巣
