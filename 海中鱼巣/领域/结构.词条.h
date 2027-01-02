#pragma once
#include "结构.场景.h"
#include "结构.语言.h"
#include "结构.特征概念.h"

namespace 海中鱼巣 {
namespace 词条内部 {
void 交付概念失败(重构_概念回执&, 重构_结构回执&) noexcept;
}
struct 重构_词条身份 { 基础数据::稳定码 编码; };
struct 重构_词条信息 {
    重构_词条身份 身份;
    重构_语言身份 语言;
    重构_材料身份 合同, 词面;
    基础数据::稳定码 来源;
    std::map<基础数据::稳定码,重构_特征身份> 特征组;
    重构_场景身份 场景;
};
struct 重构_词条结果 : 重构_结构回执 { std::optional<重构_词条信息> 信息; };
struct 重构_词条目录结果 : 重构_结构回执 { std::optional<std::vector<重构_词条身份>> 词条组; };
struct 重构_规范化输入 {
    重构_语言身份 语言;
    重构_材料身份 合同, 词面;
    std::string_view 字节;
};
struct 重构_词条键 {
    基础数据::稳定码 语言{},合同{};
    std::string 原规范化词面;
    bool operator==(const 重构_词条键&) const = default;
};
struct 重构_词条键结果 : 重构_结构回执 { std::optional<重构_词条键> 键; std::string 登记语种; };
struct 重构_词条定位结果 : 重构_结构回执 {
    std::optional<重构_特征身份> 特征;
};
class 重构_词条类 final {
    friend class 重构_世界树引用组合;
    friend class 重构_方法类;
    friend class 重构_词条范围类;
    重构_词条键结果 取键(重构_词条身份,基础数据::变化组*) const noexcept;
    friend class 重构_表达模式类;
    friend class 重构_语法初始化;
    friend class 重构_语言类;
    friend class 重构_解析类;
    friend class 重构_词序取材;
    friend class 重构_词出现类;
    bool 核片段域(重构_语言身份,重构_材料身份&,重构_结构回执&) const;
    重构_词条结果 查域内片段(重构_语言身份,重构_材料身份,std::string_view,
        基础数据::变化组* 保护=nullptr,重构_条文来源* 取源=nullptr) const;
    friend class 重构_名称类;
    friend class 重构_名称初始化;
    friend class 重构_指代初始化;
    新_基础数据集& 库_;
    const 重构_不可变材料类& 材料_;
    const 重构_语言类& 语言_;
    const 重构_场景类& 场景_;
    const 重构_特征概念类& 类型_;
    const 重构_特征类& 特征_;
    std::array<基础数据::稳定码,9> 键_{};
    bool 就绪_ = false, 首建_ = false;
    重构_词条结果 依赖读取(重构_词条身份,基础数据::变化组*) const noexcept;
    bool 可参加(const 重构_状态类&) const noexcept;
    enum class 挂接操作 { 挂接,退出,核已挂接,核已退出 };
    struct 挂接摘要 {
        基础数据::稳定码 特征{},历史{};
        std::int64_t 命中次数{};
        std::size_t 状态位{};
        基础数据::稳定码 当前{};
        std::optional<std::size_t> 动态位{};
        bool 改变{};
    };
    struct 首建材料 {
        基础数据::变化组 组;
        基础数据::读取请求 范围;
        std::array<基础数据::稳定码,5> 项{};
        std::optional<重构_非标量类型信息> 挂接;
    };
    void 核词体(基础数据::读取请求&,const std::array<基础数据::稳定码,5>&,基础数据::稳定码,
        基础数据::稳定码,基础数据::变化组*,重构_词条结果&) const;
    基础数据::读取项 生存范围(基础数据::稳定码 W) const {
        return 基础数据::读取项{基础数据::宿主字段项{W,键_[7]}};
    }
    bool 核生存(基础数据::稳定码,const std::vector<基础数据::命中>&,重构_结构回执&) const;
    重构_词条结果 已核定位(重构_规范化输入,基础数据::稳定码,首建材料*,基础数据::变化组*) const noexcept;
    重构_词条结果 定位(重构_规范化输入, 首建材料*, 基础数据::变化组* = nullptr) const noexcept;
public:
    重构_词条类(新_基础数据集& 库, const 重构_不可变材料类& 材料, const 重构_语言类& 语言,
        const 重构_场景类& 场景, const 重构_特征概念类& 类型, const 重构_特征类& 特征) noexcept
        : 库_(库), 材料_(材料), 语言_(语言), 场景_(场景), 类型_(类型), 特征_(特征) {}
    重构_词条类(const 重构_词条类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_词条结果 查询(重构_规范化输入 入) const noexcept { return 定位(入, nullptr); }
    重构_词条键结果 读取不可变键(重构_词条身份 词) const noexcept { return 取键(词,nullptr); }
    重构_词条定位结果 按类型读取词条特征(重构_词条身份,重构_概念身份) const noexcept;
    重构_词条结果 获取词条(重构_词条身份) const noexcept;
    重构_词条目录结果 读取语言词条目录(重构_语言身份) const noexcept;
    重构_词条结果 按片段查询(重构_语言身份,重构_材料身份 合同,std::string_view) const noexcept;
};
} // namespace 海中鱼巣
