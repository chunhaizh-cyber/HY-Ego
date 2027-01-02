#pragma once
#include "结构.定键取证.h"
#include "词典.义项.h"
#include <array>

namespace 海中鱼巣 {
struct 重构_材料义项 {
    基础数据::稳定码 身份,外设消息,正文;
    词典义项材料 内容;
    bool operator==(const 重构_材料义项&) const = default;
};
struct 重构_内部词典材料 {
    基础数据::稳定码 身份,组织,来源,词条语言,释义语言,合同;
    std::string 原词面,查询词面,语种,批次,原包;
    基础数据::稳定码 外设场景,查询记录;
    std::vector<重构_材料义项> 义项;
    bool operator==(const 重构_内部词典材料&) const = default;
};
struct 重构_内部词典结果 : 重构_结构回执 {
    std::optional<重构_内部词典材料> 信息;
    std::optional<重构_特征值回执> 正文回执;
};
class 重构_词典材料类 final {
    friend class 重构_世界树词典组合;
    using 码=基础数据::稳定码;
    using 组=基础数据::变化组;
    using 答=重构_结构回执;
    新_基础数据集* 库_{};
    std::array<码,31> 键_{};
    bool 核键(组&,答&) const;
    bool 查组织(码,码&,组&,答&) const;
    bool 定位(码,码,码,码&,组&,答&) const;
    bool 读(码,重构_内部词典材料&,组&,答&,std::vector<基础数据::按码项>* = nullptr) const;
    bool 准备组织退出(码,码,组&,答&) const;
    // 只能与实际 X/N 回执或本地复制持有同组参加。
    bool 准备(const 重构_内部词典材料&,组&,基础数据::端点&,答&) const;
public:
    重构_结构回执 初始化(新_基础数据集&,重构_引导方式) noexcept;
private:
    friend class 重构_停门装配;
    重构_结构回执 核交组织(const struct 重构_世界根信息&,重构_引导方式,码&) const noexcept;
};
}
