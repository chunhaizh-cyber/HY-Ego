#pragma once
#include "结构.定键取证.h"
namespace 海中鱼巣 {
// 实例只持有本次装配的定位材料，不缓存规则通过结论。
class 现实执行安全治理 final {
    friend class 重构_停门装配;
    friend class 新_任务管理线程类;
    friend class 新_自我线程类;
    using 码=基础数据::稳定码;
    std::array<码,8> 键_{};
    新_基础数据集* 库_{};
    码 根_{},自我_{},版_{};
    基础数据::库标识 标识_{};
    重构_结构回执 核交(新_基础数据集&,const 基础数据::打开结果&,码,码,bool);
    // 本口仅核适用范围，不能签发发送许可或当次执行授权。
    bool 核同窗覆盖(const 新_基础数据集&,const struct 重构_执行事实*,const struct 重构_交往内容&,
        const struct 重构_引述成文&,const struct 重构_表达条件结果&,基础数据::变化组&,重构_结构回执&) const;
    bool 读全版(基础数据::变化组&,重构_结构回执&) const;
public:
    现实执行安全治理()=default;
    现实执行安全治理(const 现实执行安全治理&)=delete;
    现实执行安全治理& operator=(const 现实执行安全治理&)=delete;
};
}
