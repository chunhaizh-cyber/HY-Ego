#include "招呼.语言服务.h"

#include <limits>
#include <stdexcept>

namespace 海中鱼巣 {
招呼语言服务::招呼语言服务(const 新_语言类& 语言,const 新_词类& 词,const 概念_名称关系类& 名称,
    const 概念_存在类& 存在概念,const 概念_特征类& 特征概念,const 新_存在类& 存在,const 新_自然语言世界树类& 语言世界) noexcept
    :语言_(语言),词_(词),名称_(名称),存在概念_(存在概念),特征概念_(特征概念),存在_(存在),语言世界_(语言世界) {}


新招呼话语结果 招呼语言服务::生成招呼话语(新招呼种类, const 新绑定指称&,
    const 新绑定指称&, const 正式表达成文参数&) const {
    return {新招呼话语状态::范围未支持};
}
} // namespace 海中鱼巣
