#pragma once

#include "新_任务类.h"

namespace 海中鱼巣::任务方法选择 {

// 调用方已核同最近一次 X、A 和当前任务、需求。此处不裁决重办资格。
bool 本次未取得目标(const 新任务执行信息& 执行, const 新任务影响评估信息& 评估) noexcept;

// 只在同一决定内比较可用方法，不能用于挑选参数、配对或回答。
稳定编码 抽取(const 新任务信息& 任务, 稳定编码 需求, std::vector<稳定编码> 方法);

} // namespace 海中鱼巣::任务方法选择
