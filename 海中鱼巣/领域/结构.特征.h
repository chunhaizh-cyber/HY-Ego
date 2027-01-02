#pragma once
#include "结构.关系合同.h"
#include "结构.特征概念.h"

namespace 海中鱼巣 {
struct 重构_特征身份 { 基础数据::稳定码 编码; };
struct 重构_直接特征结果 : 重构_结构回执 {
    std::optional<std::vector<重构_特征身份>> 身份组;
};
using 重构_准确值载体 = std::variant<std::int64_t, 基础数据::稳定码>;
struct 重构_当前投影 {
    重构_特征身份 特征;
    基础数据::稳定码 持有者, 持有边, 所属特征概念;
    std::optional<重构_准确值载体> 当前值;
};
struct 重构_当前组结果 : 重构_结构回执 {
    std::optional<std::vector<重构_当前投影>> 信息;
};
struct 重构_当前结果 : 重构_结构回执 {
    std::optional<重构_当前投影> 信息;
};

struct 重构_标量当前 {
    重构_概念身份 类型根;
    重构_当前投影 当前;
};
struct 重构_标量当前组结果 : 重构_结构回执 {
    // 只有持有范围完整且同根时才报告缺位。FT定位失败与已知缺位分开。
    std::optional<重构_概念身份> 未持有;
    std::optional<std::vector<重构_标量当前>> 信息;
};
struct 重构_历史命中 {
    基础数据::稳定码 历史{};
    重构_准确值载体 值;
    std::int64_t 次数{};
};
struct 重构_值史投影 {
    重构_当前投影 当前;
    基础数据::稳定码 类型根{};
    重构_特征材料 材料{};
    std::optional<重构_准确值载体> 标准;
    std::vector<重构_历史命中> 历史;
    std::optional<重构_全材料域> 实例全域{};
    std::optional<重构_存在快照> 当前集合{};
};
struct 重构_值史组结果 : 重构_结构回执 {
    std::optional<std::vector<重构_值史投影>> 信息;
};

struct 重构_首次历史结果 : 重构_结构回执 {
    std::optional<基础数据::稳定码> 概念;
    基础数据::稳定码 历史{};
    std::int64_t 命中次数{};
    bool 当前有值=false;
};
class 重构_特征类 final {
    friend class 重构_世界树引用组合;
    friend class 重构_世界树词典组合;
    friend class 重构_世界树变化组合;

    friend class 重构_任务承接;
    friend class 因果反向查询服务;
    重构_标量当前组结果 取受保护标量(const 重构_特征概念类&,基础数据::稳定码,
        std::span<const 重构_概念身份>,基础数据::变化组*) const noexcept;
    friend class 重构_窗口消息类;
    friend class 重构_任务类;
    bool 数量归组(const 重构_特征概念类&,const 重构_值史投影&,基础数据::变化组&,重构_结构回执&,
        const 基础数据::端点* =nullptr,const 基础数据::端点* =nullptr) const;
    bool 累计收发(const 重构_特征概念类&,const 重构_值史投影&,const 重构_值史投影&,
        std::int64_t,基础数据::稳定码,基础数据::变化组&,重构_结构回执&) const;
    bool 追加消息快照(const 重构_特征概念类&,const 重构_值史投影&,基础数据::端点,
        基础数据::变化组&,重构_结构回执&) const;
    friend class 重构_方法登记;
    friend class 重构_需求类;
    bool 取历史引用(基础数据::稳定码,基础数据::稳定码,std::vector<基础数据::稳定码>&,
        基础数据::变化组&,重构_结构回执&) const;
    bool 根目标组(基础数据::端点, const std::array<基础数据::稳定码,6>&,
        std::array<重构_特征身份,6>&, std::array<std::optional<重构_准确值载体>,6>&,
        基础数据::变化组&, 重构_结构回执&,bool 指定内容=false) const;
    bool 参加方法(struct 重构_治理参与&) const;
    friend class 重构_动态类;
    bool 参加复合(struct 重构_复合参与&) const;
    friend class 重构_关系概念类;
    bool 签发连接(重构_规范连接, 重构_连接签名&, 基础数据::变化组&, 重构_结构回执&) const;
    friend class 重构_场景类;
    friend class 重构_世界树特征组合;
    重构_当前组结果 投影组(std::span<const 重构_特征身份>,基础数据::变化组* 延取当前) const noexcept;
    bool 补当前组(std::span<重构_当前投影>,基础数据::变化组&,重构_结构回执&) const;
    friend class 重构_存在类;
    bool 定整体(const std::vector<基础数据::命中>&, const class 重构_特征概念类&, 基础数据::稳定码&,
        基础数据::变化组&, 重构_结构回执&) const;
    bool 更新整体(struct 重构_变化参与&, 基础数据::稳定码, 基础数据::稳定码, 基础数据::稳定码) const;
    bool 整体首值(基础数据::稳定码, 基础数据::稳定码, 基础数据::端点, 基础数据::端点,
        bool, 基础数据::变化组&, 重构_结构回执&, bool 已解除 = false, 基础数据::稳定码 另一 = {}, bool 复归 = false) const;
    bool 清除当前(基础数据::稳定码, 基础数据::稳定码, 基础数据::变化组&, 重构_结构回执&) const;
    friend class 重构_特征概念类;
    struct 命中准备 {
        基础数据::稳定码 当前字段{}, 标准字段{}, 命中字段{};
        std::int64_t 最大{}, 本次数{};
    };
    bool 取颜色值史(struct 重构_颜色参与&, 命中准备&) const;
    bool 准备颜色命中(重构_颜色参与&, const 命中准备&) const;
    新_基础数据集& 库_;
    std::array<基础数据::稳定码, 7> 键_{};
    bool 就绪_ = false;
    friend class 重构_词条类;
    基础数据::读取项 所属实例项(基础数据::稳定码 类) const {
        return 基础数据::读取项{基础数据::目标引用项{类,键_[2]}};
    }
    基础数据::读取项 当前引用项(基础数据::稳定码 值,基础数据::稳定码 类) const {
        using namespace 基础数据;
        return 读取项{目标引用项{值,键_[3]},{{键_[2],字段内容{类}}}};
    }
    基础数据::读取项 当前值项(基础数据::稳定码 本) const {
        return 基础数据::读取项{基础数据::宿主字段项{本,键_[3]}};
    }
    bool 取当前引用(const std::vector<基础数据::命中>& 行,基础数据::稳定码 本,
        基础数据::稳定码& 值,重构_结构回执& 回) const {
        auto* 字=定键内部::单字段(行,本,键_[3],回);
        if(!字)return false;
        auto* 人=std::get_if<基础数据::稳定码>(&字->内容);
        if(!人){回.状态=重构_结构结论::引用冲突;return false;}
        值=*人;
        return true;
    }
    bool 核反向引用(const 基础数据::命中& 项,基础数据::稳定码 目标,bool 当前,基础数据::稳定码& 本) const {
        using namespace 基础数据;
        auto* 字=项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
        if(!字 || 字->编码!=项.编码 || 字->键!=键_[当前 ? 3 : 2] || 字->内容!=字段内容{目标})return false;
        本=字->宿主;
        return true;
    }
    bool 核持有组(基础数据::稳定码,const std::vector<基础数据::命中>&,
        std::map<基础数据::稳定码,重构_特征身份>&,基础数据::变化组&,重构_结构回执&) const;
    std::array<基础数据::稳定码,3> 全域键_{};
    bool 实例域就绪_ = false;
    void 参加数值首值(基础数据::端点, std::int64_t, 基础数据::变化组&) const;
    void 参加首次命中(基础数据::端点, 基础数据::端点, 基础数据::变化组&) const;
    bool 参加文本首值(基础数据::本片位置, 基础数据::稳定码,
        std::optional<基础数据::稳定码>, 基础数据::变化组&, 重构_结构回执&) const;
    void 追加首次历史(基础数据::端点, 基础数据::写入内容, 基础数据::变化组&) const;
    void 参加新快照(基础数据::稳定码, 基础数据::稳定码, 基础数据::本片位置, 基础数据::变化组&) const;
    void 参加未知(基础数据::端点, 基础数据::稳定码, 基础数据::变化组&) const;
    friend class 重构_状态类;
    struct 值史行 {
        重构_值史投影 实;
        基础数据::稳定码 所属字段{}, 当前字段{}, 标准字段{};
        std::vector<基础数据::稳定码> 计数栏;
    };
    bool 取值史(std::span<const 重构_特征身份>, std::vector<值史行>&,
        基础数据::变化组&, 重构_结构回执&) const;
    bool 核值史组(const 重构_特征概念类&, const 重构_特征值类&, std::span<const 重构_特征身份>,
        std::vector<重构_值史投影>&, 基础数据::变化组&, 重构_结构回执&, std::string* 单项原文=nullptr) const;
    bool 核实例全域(std::span<值史行>, 基础数据::变化组&, 重构_结构回执&) const;
    struct 单史 {
        基础数据::稳定码 点{},持有者{},类型{},值{},历史{},计数栏{};
        std::int64_t 命中次数{};
        bool 当前有值=false;
    };
    bool 核单史(基础数据::稳定码,基础数据::变化组&,单史&,重构_结构回执&) const;
    bool 参加枚举变化(基础数据::稳定码,基础数据::稳定码,std::int64_t,std::int64_t,
        基础数据::变化组&,重构_结构回执&) const;
    bool 参加挂接(const 值史行&, 基础数据::稳定码, bool, 基础数据::变化组&, 重构_结构回执&) const;
public:
    重构_首次历史结果 读取首次历史(重构_特征身份) const noexcept;
    explicit 重构_特征类(新_基础数据集& 库) noexcept : 库_(库) {}
    重构_特征类(const 重构_特征类&) = delete;
    重构_特征类& operator=(const 重构_特征类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_结构回执 初始化实例全域(重构_引导方式) noexcept;
    重构_标量当前组结果 按持有者读取标量当前组(const 重构_特征概念类&, 基础数据::稳定码,
        std::span<const 重构_概念身份>) const noexcept;
    重构_值史组结果 读取值史组(const 重构_特征概念类&, const 重构_特征值类&,
        std::span<const 重构_特征身份>) const noexcept;
    重构_当前组结果 读取当前组(std::span<const 重构_特征身份>) const noexcept;
    重构_当前结果 读取当前投影(重构_特征身份) const noexcept;
};

namespace 特征结构内部 {
inline constexpr std::int64_t 持有角色 = 9110;
bool 提取准确值(const std::vector<基础数据::命中>&, const 基础数据::稳定码&,
    const 基础数据::稳定码&, std::optional<重构_准确值载体>&, 重构_结构回执&);
}
} // namespace 海中鱼巣
