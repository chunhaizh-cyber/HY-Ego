#pragma once

#include "新_任务类.h"

namespace 海中鱼巣::任务方法选择 {

// 调用方已核同最近一次 X、A 和当前任务、需求。此处不裁决重办资格。
bool 本次未取得目标(const 新任务执行信息& 执行, const 新任务影响评估信息& 评估) noexcept;

// 输入已按方法核明唯一适用配对并通过资格、优先级和上次失败核验。方向零表示无有向证据。
struct 可用项 final { 稳定编码 方法,配对; int 效果方向; };
std::optional<稳定编码> 按目标选择(const 新任务信息& 任务,稳定编码 D,
    const std::vector<可用项>& 候选,int 上级方向,const std::optional<新方法信息>& S,
    新方法选择条件& 条件,std::optional<稳定编码>& 命中);

// 只在同一决定内比较可用方法，不能用于挑选参数、配对或回答。
稳定编码 抽取(const 新任务信息& 任务, 稳定编码 需求, std::vector<稳定编码> 方法);

} // namespace 海中鱼巣::任务方法选择
