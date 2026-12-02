#include "词典.语言学习服务.h"

namespace 海中鱼巣 {
词典语言学习服务::词典语言学习服务(新_任务类&, 新_需求类&, 新_词类&, 新_特征类&,
    新_语言类&, 词典材料类&, 新_自然语言世界树类&, const 概念_名称关系类&,
    std::filesystem::path, std::shared_ptr<const 离线词典数据源>,
    std::string, 稳定编码, std::chrono::milliseconds) {}

词典语言学习服务::~词典语言学习服务() = default;

新词典释义处理状态 词典语言学习服务::接纳当前任务(稳定编码) const noexcept {
    return 新词典释义处理状态::转换已停用;
}

新词典释义处理状态 词典语言学习服务::接纳执行材料(稳定编码, 稳定编码) const noexcept {
    return 新词典释义处理状态::转换已停用;
}
} // namespace 海中鱼巣
