#pragma once

#include "../核心/新_基础数据集.服务.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace 海中鱼巣 {

enum class 重构_引导方式 { 受控首建, 原库重开 };

enum class 重构_材料类型 : std::int64_t {
    U64数组 = 1, I64数组 = 2, UTF8字符串 = 3, 二维二值格 = 4, 三维二值格 = 5
};
using 重构_原始材料 = std::variant<std::vector<std::uint64_t>,
    std::vector<std::int64_t>, std::string>;

struct 重构_材料输入 {
    重构_材料类型 类型;
    重构_原始材料 材料;
};

struct 重构_特征值信息 {
    基础数据::稳定码 节点;
    重构_材料输入 内容;
};

enum class 重构_特征值结论 {
    就绪, 属于, 非本类, 已读取, 未初始化, 输入非法, 未找到, 类别不符,
    材料缺失, 重复身份, 结构损坏, 范围未开放, 前提变化, 并发冲突,
    未开放或已停门, 资源失败, 发布未定, 保存故障, 内部不一致,
    新建, 复用, 重复候选, 已发表读回失败,
    材料类型不相容, 材料格式非法, 未规范化全零, 关系损坏, 仍被引用, 已回收
};

enum class 重构_特征值步骤 { 输入, 七键查找, 建立单键, 七键复核, 节点定位, 字段核验, 交付,
    验输入, 同值查询, 核候选, 建立原值, 竞争复读, 按码读回, 压缩定位, 路径复核, 引用闭包, 回收发布 };

struct 重构_特征值回执 {
    重构_特征值结论 状态 = 重构_特征值结论::内部不一致;
    重构_特征值步骤 步骤 = 重构_特征值步骤::输入;
    std::optional<基础数据::回执> 底座;
    基础数据::确定性 发表情况 = 基础数据::确定性::未发表;
    基础数据::保存结论 保存情况 = 基础数据::保存结论::不适用;
};

enum class 重构_结构键状态 { 未完成, 原有, 本次建立, 并发取得 };

struct 重构_结构键回执 {
    重构_结构键状态 状态 = 重构_结构键状态::未完成;
    基础数据::稳定码 宿主, 自键字段;
    // 有值表示已调用发布。即使后续复核失败也保留原回执。
    std::optional<基础数据::发布结果> 发表;
};

struct 重构_初始化结果 : 重构_特征值回执 {
    std::optional<std::size_t> 键位;
    std::array<重构_结构键回执, 7> 逐键;
};

struct 重构_类型结果 : 重构_特征值回执 {};
struct 重构_读取结果 : 重构_特征值回执 {
    std::optional<重构_特征值信息> 信息;
};

struct 重构_保存结果 : 重构_特征值回执 {
    std::optional<基础数据::稳定码> 节点, 已发表定位码;
    std::optional<基础数据::发布结果> 发表;
    std::optional<重构_特征值结论> 读回失败原因;
};

struct 重构_回收结果 : 重构_特征值回执 {
    std::optional<基础数据::发布结果> 发表;
};

// 由宿主串行初始化，交付后绑定只读。重新核验和销毁前由宿主收尽调用。
class 重构_特征值类 final {
public:
    explicit 重构_特征值类(新_基础数据集& 实例) noexcept;
    重构_特征值类(const 重构_特征值类&) = delete;
    重构_特征值类& operator=(const 重构_特征值类&) = delete;

    重构_初始化结果 初始化(重构_引导方式 方式) noexcept;
    重构_类型结果 是特征值节点(const 基础数据::稳定码& 节点) const noexcept;
    重构_读取结果 获取特征值(const 基础数据::稳定码& 节点) const noexcept;
    重构_读取结果 查询特征值(const 重构_材料输入& 输入) const noexcept;
    重构_保存结果 保存或取得特征值(const 重构_材料输入& 输入) noexcept;
    重构_回收结果 回收特征值(const 基础数据::稳定码& 编码) noexcept;

private:
    void 追加原值(基础数据::稳定码,基础数据::稳定码,基础数据::读取请求&) const;
    const 基础数据::直接值* 核原值(const 基础数据::读取结果&,std::size_t,基础数据::稳定码,基础数据::稳定码,
        重构_材料类型,struct 重构_结构回执&) const;
    基础数据::读取项 内容范围(基础数据::稳定码 本) const {
        return 基础数据::读取项{基础数据::宿主字段项{本,键_[5]}};
    }
    bool 核内容(const 基础数据::读取结果&,基础数据::稳定码,const 基础数据::直接值&,重构_结构回执&) const;
    friend class 重构_特征概念类;
    friend class 重构_世界树引用组合;
    bool 核无符号单值(基础数据::稳定码,std::uint64_t&,基础数据::变化组&,重构_结构回执&) const;
    bool 参加无符号单值(std::uint64_t,基础数据::端点&,基础数据::变化组&,重构_结构回执&) const;
    新_基础数据集& 数据集_;
    std::array<基础数据::稳定码, 7> 键_{}, 自键字段_{};
    bool 已绑定_ = false;
    bool 就绪_ = false;

    void 点读(const 基础数据::稳定码& 编码, 重构_特征值回执& 结果,
        std::optional<重构_特征值信息>* 信息) const noexcept;
};

} // namespace 海中鱼巣
