#pragma once
#include "模拟任务需求来源.读取.h"

namespace 海中鱼巣 {
class 结构化服务要求服务;
class 模拟任务需求来源服务 final : public 模拟任务需求来源读取接口 {
public:
    模拟任务需求来源服务(const 新_任务类&,const 新_需求类&,
        const 结构化服务要求服务&,const 新_自然语言世界树类&) noexcept;
    新模拟业务来源读回<新模拟任务来源投影> 读取任务来源(稳定编码) const override;
    新模拟业务来源读回<新模拟需求来源投影> 读取需求来源(稳定编码) const override;
    新模拟需求来源结果<服务要求理解信息> 读取模拟理解来源(稳定编码) const override;
    新模拟需求来源结果<服务要求确认信息> 读取模拟确认来源(稳定编码) const override;
    新模拟需求来源结果<新部分服务要求材料> 读取模拟要求来源(稳定编码) const override;
    新模拟需求来源结果<新模拟需求构造依据> 读取模拟构造依据() const override;
    新自然语言场景复制结果 读取语言场景来源(稳定编码) const override;
private:
    const 新_任务类& 任务_;
    const 新_需求类& 需求_;
    const 结构化服务要求服务& 服务要求_;
    const 新_自然语言世界树类& 语言_;
};
}
