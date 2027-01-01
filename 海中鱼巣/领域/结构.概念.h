#pragma once

#include "结构.特征概念.h"
#include "结构.动态概念.h"
#include <span>
#include "结构.存在概念引用.h"

namespace 海中鱼巣 {
enum class 重构_本体类别 { 存在, 特征, 动态, 因果链 };

struct 重构_本体根 {
    重构_概念身份 身份;
    重构_本体类别 类别;
    // 根按定义无上位，读取同时核验入边为空。
    std::array<重构_概念身份, 0> 直接上位;
};
using 重构_四本体根 = std::array<重构_本体根, 4>;

struct 重构_四根结果 : 重构_概念回执 {
    std::optional<重构_四本体根> 根组;
};
struct 重构_本体根结果 : 重构_概念回执 {
    std::optional<重构_本体根> 根;
};

// 宿主按数据集持有，先于服务构造并在收尽读者后销毁。仅服务能写入。
class 重构_四根引用 final {
    friend class 重构_概念类;
    std::optional<重构_四本体根> 已绑定_;
    bool 就绪_ = false;
public:
    重构_四根引用() = default;
    重构_四根引用(const 重构_四根引用&) = delete;
    重构_四根引用& operator=(const 重构_四根引用&) = delete;
    std::optional<重构_四本体根> 获取() const noexcept {
        return 就绪_ ? 已绑定_ : std::nullopt;
    }
};

class 重构_概念类 final {
    friend class 重构_特征概念类;
    friend class 重构_动态概念类;
    friend class 重构_先天概念类;
    新_基础数据集& 库_;
    重构_四根引用& 引用_;
    重构_特征概念类 特征_;
    重构_动态概念类 动态_;
    重构_存在概念引用类 存在引用_;
    std::array<基础数据::稳定码, 9> 键_{};
    bool 就绪_ = false;
    bool 首建_ = false;
    static 基础数据::读取项 标记项(const char* 文);
    static bool 读(新_基础数据集&, const 基础数据::读取请求&, 基础数据::读取结果&, 重构_概念回执&);
    static bool 定位(新_基础数据集&, std::span<const char* const>,
        std::span<基础数据::稳定码>, 重构_概念回执&);
    static void 加标记(基础数据::变化组&, const char*, std::optional<基础数据::端点> 父 = {});
    static bool 提交(新_基础数据集&, 基础数据::变化组&&, 重构_概念回执&);
    static void 失败(重构_概念回执&, 重构_概念结论) noexcept;
    static bool 核标记(const std::vector<基础数据::命中>&, const char*,
        const 基础数据::稳定码&, 重构_概念回执&);
    重构_四根结果 取四根(基础数据::变化组*) const noexcept;
    struct 本体标识 {
        基础数据::稳定码 类型字段,存在类别,特征类别,动态类别,存在根,特征根,动态根;
    };
    本体标识 取本体标识() const noexcept { return {键_[0],键_[1],键_[2],键_[3],键_[5],键_[6],键_[7]}; }
    bool 占用本体身份(基础数据::稳定码 点) const noexcept {
        for(const auto& 身份:键_)if(点==身份)return true;
        return false;
    }
    bool 核特征归属(bool 含存在,重构_四本体根& 根,重构_概念回执& 回,基础数据::变化组& 组) const {
        return 核根(含存在 ? 0 : 1,2,键_,根,回,&组);
    }
    bool 核根(std::size_t 起, std::size_t 末, const std::array<基础数据::稳定码, 9>&,
        重构_四本体根&, 重构_概念回执&, 基础数据::变化组* = nullptr) const;
public:
    重构_概念类(新_基础数据集& 库, 重构_四根引用& 引用) noexcept;
    重构_概念类(const 重构_概念类&) = delete;
    重构_概念类& operator=(const 重构_概念类&) = delete;
    重构_四根结果 初始化(重构_引导方式 方式) noexcept;
    重构_四根结果 读取四根() const noexcept;
    重构_四根结果 参加四根核验(重构_根读证&) const noexcept;
    重构_本体根结果 读取本体根(重构_本体类别 类别) const noexcept;
    重构_本体根结果 核验本体根(const 重构_概念身份& 身份) const noexcept;
    重构_结构回执 初始化存在引用(重构_引导方式 方式) noexcept;
    const 重构_存在概念引用类& 存在引用() const noexcept { return 存在引用_; }
    重构_动态概念类& 动态概念() noexcept { return 动态_; }
    重构_特征概念类& 特征概念() noexcept { return 特征_; }
};
} // namespace 海中鱼巣
