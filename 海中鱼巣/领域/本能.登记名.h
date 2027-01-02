#pragma once
#include <string_view>

namespace 海中鱼巣 {
inline constexpr std::string_view 新本能函数登记名_计数="builtin.count.objects.v1";
inline constexpr std::string_view 新本能函数登记名_按归类材料挂接词条 = "builtin.word.classification.apply.v1";
inline constexpr std::string_view 新本能函数登记名_语言片段分词 = "builtin.language.segment.v1";
inline constexpr std::string_view 新本能函数登记名_未登记片段建立或取得词条 = "builtin.language.word.admit.v1";
inline constexpr std::string_view 新本能函数登记名_查词典 = "builtin.dictionary.lookup.v1";
inline constexpr std::string_view 新本能函数登记名_通用询问 = "builtin.ask.v1";
inline constexpr std::string_view 新本能函数登记名_向交互窗口表达 = "builtin.expression.window.send.v1";
inline constexpr std::string_view 新本能函数登记名_获取交互者 =
    "builtin.interactor.acquire.v1";
// v5（5380 §3.4）：6参数，在当前交互场景中确认交互者为服务对象；v4 已删除（AGENTS §5）。
inline constexpr std::string_view 新本能函数登记名_获取服务对象 =
    "builtin.service_object.acquire.v5";
inline constexpr std::string_view 新本能函数登记名_获取服务对象新需求 =
    "builtin.service_object.demand.acquire_new.v1";
inline constexpr std::string_view 新本能函数登记名_补全指定需求 =
    "builtin.demand.complete.v1";
inline constexpr std::string_view 新本能函数登记名_获取服务对象需求节点 =
    "builtin.service_object.demand.acquire_node.v1";
// 通用本能“进入场景”（6220 §2，R94/R95）。
inline constexpr std::string_view 新本能函数登记名_进入场景 =
    "builtin.self.enter_scene.v1";
} // namespace 海中鱼巣
