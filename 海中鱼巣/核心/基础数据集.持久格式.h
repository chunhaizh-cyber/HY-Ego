#pragma once
#include "基础数据集.h"
#include <exception>

// 数据集内部的已解析差量。所有取材均在原独占锁内完成，记录不保留指针。
namespace 海中鱼巣 {
// 在独占锁内核对耐久提交至原接口交付这一段，异常时禁止把已提交组报作可重试。
struct 基础数据集::写入守卫 final {
    基础数据集& 数据;
    bool 仅有布尔或编码;
    int 原异常数 = std::uncaught_exceptions();
    ~写入守卫() noexcept;
};
struct 持久写入资源失败 final {};
struct 恢复期间拒绝写入 final {};

struct 基础数据集::结构写集 final {
    std::vector<std::uint8_t> 字节;
    std::uint64_t 条数 = 0;
    void 收集(const 基础节点* 前, const 基础节点* 后);
    void 收集(const 基础外部关系* 前, const 基础外部关系* 后);
    void 收集(const 基础字段关系* 前, const 基础字段关系* 后);

    template<class 记录>
    void 新增(const 记录& 后) { 收集(nullptr, &后); }
    template<class 记录>
    void 删除(const 记录& 前) { 收集(&前, nullptr); }
    template<class 记录>
    void 替换(const 记录& 前, const 记录& 后) {
        if (前 != 后) 收集(&前, &后);
    }
    template<class 表类型>
    void 收集新号(const 表类型& 表, std::uint64_t 起点) {
        for (auto 项 = 表.lower_bound(起点); 项 != 表.end(); ++项) 新增(项->second);
    }
};
} // namespace 海中鱼巣
