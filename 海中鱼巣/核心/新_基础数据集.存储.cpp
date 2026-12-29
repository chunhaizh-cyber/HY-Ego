#include "新_基础数据集.存储.h"

#include <algorithm>
#include <limits>
#include <set>

namespace 海中鱼巣::基础数据 {
namespace {
using 时钟 = std::chrono::steady_clock;
using namespace std::chrono_literals;
稳定码 进一(const 稳定码& 码) { return 编码器::扩展界(码, 1); }
字节串 写描述(const 生效记录& 描述) {
    字节串 串;
    编码器::编码写出(串, 描述.序);
    编码器::编码写出(串, 描述.排他界);
    编码器::编码写出(串, 描述.已存);
    编码器::编码写出(串, 描述.检查界);
    介质::写定位(串, 描述.清单);
    介质::写定位(串, 描述.尾);
    串.insert(串.end(), 描述.前序.begin(), 描述.前序.end());
    串.push_back(描述.已核收 ? 1 : 0);
    return 串;
}
生效记录 读描述(字节段 串) {
    生效记录 描述;
    描述.序 = 编码器::编码读入(串);
    描述.排他界 = 编码器::编码读入(串);
    描述.已存 = 编码器::编码读入(串);
    描述.检查界 = 编码器::编码读入(串);
    描述.清单 = 介质::读定位(串);
    描述.尾 = 介质::读定位(串);
    if (串.size() != 描述.前序.size()+1 || 串.back() > 1 || 描述.序 == 稳定码{} || 描述.排他界 == 稳定码{}
        || 描述.检查界 > 描述.已存 || 描述.清单.族 != 文件族::清单 || 描述.清单.组 != 描述.检查界
        || 描述.尾.组 != 描述.已存 || 描述.尾.族 != (描述.已存 == 稳定码{} ? 文件族{} : 文件族::日志))
        throw 结论::恢复证据冲突;
    std::copy_n(串.begin(), 描述.前序.size(), 描述.前序.begin());
    描述.已核收 = 串.back() == 1;
    return 描述;
}
bool 连续描述(const 生效记录& 前, const 生效记录& 后, const 校验值& 前和) {
    return 进一(前.序) == 后.序 && 前和 == 后.前序 && 前.排他界 <= 后.排他界 &&
        前.已存 <= 后.已存 && 前.检查界 <= 后.检查界 && (!前.已核收 || 后.已核收) &&
        (前.已存 != 后.已存 || 前.尾 == 后.尾) && (前.检查界 != 后.检查界 || 前.清单 == 后.清单);
}
std::pair<生效记录, unsigned> 读生效(介质& 盘) {
    std::array<字节串, 2> 首, 末;
    for (unsigned 槽 = 0; 槽 < 2; ++槽) {
        首[槽] = 盘.读完整帧(槽, 0);
        末[槽] = 盘.读完整帧(槽, 1);
    }
    for (unsigned 槽 = 0; 槽 < 2; ++槽) {
        if (首[槽].empty() || 首[槽] != 末[槽]) continue;
        auto 候选 = 读描述(首[槽]);
        const auto 另 = 1 - 槽;
        if (末[另].empty()) {
            if (槽 || 候选.序 != 进一({}) || 候选.前序 != 校验值{}) continue;
        } else if (!连续描述(读描述(末[另]), 候选, 介质::摘要(末[另]))) continue;
        if (首[另] != 末[另] && (首[另].empty() ||
            !连续描述(候选, 读描述(首[另]), 介质::摘要(首[槽])))) continue;
        return {候选, 槽};
    }
    throw 结论::恢复证据冲突;
}

字节串 变化写出(std::span<const 改动> 组, std::uint64_t 长度) {
    字节串 串;
    串.reserve(长度);
    编码器::编码写出(串, 组.size());
    for (const auto& 项 : 组) {
        串.push_back(!项.旧 ? 1 : 项.新 ? 2 : 3);
        if (项.新) 编码器::编码写出(串, *项.新);
        else {
            串.push_back(static_cast<std::uint8_t>(项.旧->index()+1));
            std::visit([&](auto& 值) { 编码器::编码写出(串, 值.编码); }, *项.旧);
        }
    }
    return 串;
}

std::vector<改动> 变化读入(const 根引& 根, 字节段 串, const 稳定码& 界) {
    const auto 数 = 编码器::编码读入计数(串);
    if (!数 || 数 > 串.size()/11) throw 结论::恢复证据冲突;
    std::vector<改动> 组;
    for (std::uint64_t 位 = 0; 位 < 数; ++位) {
        if (串.size() < 2) throw 结论::材料不完整;
        const auto 操作 = 串.front();
        const auto 类 = static_cast<种类>(串[1]);
        if (操作 < 1 || 操作 > 3 || 类 < 种类::节点 || 类 > 种类::字段) throw 结论::格式不支持;
        串 = 串.subspan(1);
        改动 项;
        稳定码 码;
        if (操作 == 3) {
            串 = 串.subspan(1);
            码 = 编码器::编码读入(串);
        } else {
            项.新 = std::make_shared<记录>(编码器::编码读入(串, 类));
            std::visit([&](auto& 值) { 码 = 值.编码; }, *项.新);
        }
        if (码 == 稳定码{} || 码 >= 界) throw 结论::恢复证据冲突;
        项.旧 = 页树::定位页(根, 码);
        if ((操作 == 1) != !项.旧 || (项.旧 && 项.旧->index()+1 != static_cast<unsigned>(类)))
            throw 结论::恢复证据冲突;
        if (操作 == 2) {
            if (类 == 种类::节点) throw 结论::恢复证据冲突;
            if (类 == 种类::字段) {
                auto& 原 = std::get<字段关系>(*项.旧);
                auto& 后 = std::get<字段关系>(*项.新);
                if (原.宿主 != 后.宿主 || 原.键 != 后.键) throw 结论::恢复证据冲突;
            }
        }
        组.push_back(std::move(项));
    }
    if (!串.empty()) throw 结论::恢复证据冲突;
    return 组;
}

void 核全根(const 根引& 根, const 稳定码& 界) {
    if (!根->顶) return;
    // 此时只准打开者遍历，下一次重放、落页或正式开放前销毁核读句柄。
    auto& 读口 = 根->顶->预算->恢复读口;
    if (读口) throw 结论::内部不一致;
    读口.emplace();
    struct 收口 {
        std::optional<介质::页核读>& 口;
        ~收口() { 口.reset(); }
    } 收{读口};
    稳定码 应有, 实存;
    遍历 游;
    键位 上;
    auto 核点 = [&](const 稳定码& 码) {
        auto 点 = 页树::定位页(根, 码);
        if (!点 || !std::holds_alternative<节点>(*点)) throw 结论::恢复证据冲突;
    };
    while (auto* 槽 = 游.下项(根->顶, {}, false)) {
        const auto& 键 = 槽->键;
        if (键 <= 上 || 键.码 >= 界) throw 结论::恢复证据冲突;
        上 = 键;
        if (键.表 != 索引::主表) {
            实存 = 进一(实存);
            continue;
        }
        const auto& 原 = 槽->值;
        if (!原) throw 结论::恢复证据冲突;
        auto 键组 = 页树::记录键(*原);
        if (键组.empty() || 键组.front() != 键) throw 结论::恢复证据冲突;
        if (auto* 边 = std::get_if<外部关系>(原.get())) { 核点(边->源); 核点(边->目标); }
        if (auto* 字段 = std::get_if<字段关系>(原.get())) {
            核点(字段->宿主); 核点(字段->键);
            if (auto* 引 = std::get_if<稳定码>(&字段->内容)) 核点(*引);
        }
        // 每个主码唯一，每条记录在每个索引至多派生一键。由主记录逐一
        // 查得完全相同的键，证明没有遗漏，再用全序扫描的总数排除多余键。
        // 不按每条索引重新装入同一主记录的长值。正常范围命中仍须回核原件。
        for (const auto& 附 : 键组) {
            遍历 反;
            auto* 回 = 反.下项(根->顶, 附, false);
            if (!回 || 回->键 != 附) throw 结论::恢复证据冲突;
            if (附.表 != 索引::主表) 应有 = 进一(应有);
        }
    }
    if (实存 != 应有) throw 结论::恢复证据冲突;
}
}

占额::~占额() {
    if (所属 && !已交) {
        {
            std::lock_guard 锁(所属->队门);
            所属->占字节 -= 暂放.front().字节;
            --所属->占组;
        }
        所属->完成.notify_all();
    }
}

存储器::存储器(页树& 基底, std::atomic_bool& 停, const 打开请求& 输入)
    : 树(基底), 停门(停), 字节限(输入.队列字节), 组限(输入.队列组数) {
    if (!组限 || !字节限) throw 结论::入口非法;
    树.预算->盘 = &盘;
    打开与重建(输入);
    预留目标 = 已预留 = 生效.排他界;
    连续 = 生效.已存;
    已检查 = 生效.检查界;
    已核收 = 生效.已核收;
    最近 = 树.固定当前根();
    工作者 = std::thread([this] { 推进存储(); });
}
存储器::~存储器() {
    { std::lock_guard 锁(队门); 收工 = true; }
    通知.notify_all();
    if (工作者.joinable()) 工作者.join();
}
稳定码 存储器::起号() const { return 已预留; }
bool 存储器::已引导() const { return 已核收; }

void 存储器::预留号段(const 稳定码& 界) {
    std::unique_lock 锁(队门);
    if (故障 != 结论{}) throw 故障;
    if (已预留 >= 界) return;
    预留目标 = (std::max)({预留目标, 界, 编码器::扩展界(已预留, 4096)});
    通知.notify_one();
    完成.wait(锁, [&] { return 故障 != 结论{} || 已预留 >= 界; });
    if (故障 != 结论{}) throw 故障;
}
void 存储器::保留队列额度(占额& 票, const 根引& 根, std::span<const 改动> 项) {
    auto& 组 = 票.所属 ? 票.暂放.front() : 票.暂放.emplace_back();
    组.根 = 根;
    // 先按正式格式计量。排队者不在额度之外持有另一份完整日志。
    字节串 头;
    编码器::编码写出(头, 项.size());
    const auto 上限 = (std::min)(字节限, std::uint64_t{128} << 20);
    std::uint64_t 长度 = 头.size();
    for (auto& 变 : 项) {
        auto 宽 = 变.新 ? 编码器::编码长度(*变.新) :
            1 + std::visit([](auto& 值) { return 编码器::编码长度(值.编码); }, *变.旧);
        if (长度 >= 上限 || 宽 >= 上限 - 长度) throw 结论::资源失败;
        长度 += 宽 + 1;
    }
    const auto 应占 = 长度 + 1024 + 4 * 编码器::编码长度(根->序);
    if (应占 > 上限) throw 结论::资源失败;
    std::unique_lock 锁(队门);
    if (故障 != 结论{}) throw 故障;
    if (票.所属 && 应占 > 组.字节) {
        // 禁止多位重办者各占一部分额度等另一部分。
        占字节 -= 组.字节;
        --占组;
        票.所属 = nullptr;
        完成.notify_all();
    }
    if (!票.所属) {
        auto 可收 = [&] {
            const auto 限 = 回收受阻 ? (std::min)(组限, std::uint64_t{128}) : 组限;
            const auto 容量 = 回收受阻 ? (std::max)(应占, 字节限 / 2) : 字节限;
            return 占组 < 限 && 占字节 <= 容量 - 应占;
        };
        if (!等额.empty() || !可收()) {
            auto 位 = 等额.insert(等额.end(), &票);
            通知.notify_one();
            bool 成功{};
            const auto 始 = 时钟::now();
            try {
                成功 = 完成.wait_for(锁, 票.余等, [&] {
                    return 故障 != 结论{} || (位 == 等额.begin() && 可收());
                });
            } catch (...) {
                等额.erase(位);
                完成.notify_all();
                throw;
            }
            等额.erase(位);
            if (!等额.empty()) 完成.notify_all();
            if (故障 != 结论{}) throw 故障;
            if (!成功) throw 结论::资源失败;
            票.余等 -= (std::min)(票.余等, 时钟::now() - 始);
        }
        票.所属 = this;
        ++占组;
        占字节 += 应占;
    } else if (组.字节 > 应占) {
        占字节 -= 组.字节 - 应占;
        完成.notify_all();
    }
    组.排入 = 时钟::now();
    组.字节 = 应占;
    锁.unlock();
    组.变化 = 变化写出(项, 长度);
    if (组.变化.size() != 长度) throw 结论::内部不一致;
}
void 存储器::推进存储(占额& 票) {
    auto 目标 = 票.暂放.front().根->序;
    std::unique_lock 锁(队门);
    if (故障 != 结论{}) throw 故障;
    待写.splice(待写.end(), 票.暂放);
    票.已交 = true;
    压力 = true;
    通知.notify_one();
    // 独占引导已经交给介质，不能再分配屏障条目或允许上层重发。
    try {
        完成.wait(锁, [&] { return 连续 >= 目标 || 故障 != 结论{}; });
        if (故障 != 结论{}) throw 结论::提交未定;
    } catch (...) { 停门 = true; throw 结论::提交未定; }
}

void 存储器::推进存储() noexcept {
    结论 失败{};
    try {
        // 按首次开始写出的次序完成检查点。迟到的较低请求由当前较高目标覆盖。
        根引 进行中;
        bool 让写{};
        for (;;) {
            std::list<待存组> 批;
            稳定码 新界;
            bool 做核收{};
            根引 检查根;
            {
                std::unique_lock 锁(队门);
                for (;;) {
                    if (收工) return;
                    if (预留目标 > 已预留) { 新界 = 预留目标; break; }
                    if (请求核收 && !已核收 && 待写.empty()) { 做核收 = true; break; }
                    if (!待检查.empty() && 待检查.begin()->first <= 连续 && (!让写 || 待写.empty())) {
                        if (!进行中) 进行中 = 待检查.begin()->second;
                        检查根 = 进行中;
                        break;
                    }
                    if (!待写.empty()) {
                        auto 截止 = 待写.front().排入 + 10ms;
                        if (让写 || 压力 || !等额.empty() || 待写.size() >= 组限 || !屏障.empty() || 待写.size() >= 128 || 占字节 >= (1u << 20) || 时钟::now() >= 截止) {
                            压力 = false;
                            const auto 目标 = 屏障.upper_bound(连续);
                            std::uint64_t 大小{};
                            while (!待写.empty() && 批.size() < 128 && 大小 < (1u << 20)) {
                                大小 += 待写.front().字节;
                                批.splice(批.end(), 待写, 待写.begin());
                                if (目标 != 屏障.end() && 批.back().根->序 >= *目标) break;
                                if (!待检查.empty() && 待检查.begin()->first > 连续 && 批.back().根->序 >= 待检查.begin()->first) break;
                            }
                            break;
                        }
                        通知.wait_until(锁, 截止);
                    } else 通知.wait(锁);
                }
            }
            if (新界 != 稳定码{} || 做核收) {
                auto 下一 = 生效;
                if (做核收) 下一.已核收 = true;
                else 下一.排他界 = 新界;
                切换生效记录(std::move(下一));
            } else if (检查根) {
                // 已确认页可在本次检查点未完成时换出；下一轮从尚未落位的路径继续。
                const auto 顶 = 树.构造变化页(检查根, 32);
                if (!顶) { 让写 = true; continue; }
                auto 尾 = 生效.尾;
                std::uint64_t 保留{};
                while (尾.组 > 检查根->序) {
                    auto 本 = 盘.读完整帧(尾);
                    字节段 读(本);
                    保留 += 尾.长度;
                    auto 前 = 介质::读定位(读);
                    if (进一(前.组) != 尾.组) throw 结论::恢复证据冲突;
                    尾 = 前;
                }
                if (尾.组 != 检查根->序 || 检查根->序 <= 生效.检查界) throw 结论::内部不一致;
                写检查点(检查根, 尾, *顶);
                未入点 = 保留;
                进行中.reset();
                让写 = true;
            } else {
                auto 下一 = 生效;
                让写 = false;
                std::vector<帧位> 新帧;
                新帧.reserve(批.size());
                for (const auto& 组 : 批) {
                    if (组.根->序 != 进一(下一.已存)) throw 结论::内部不一致;
                    字节串 串;
                    介质::写定位(串, 下一.尾);
                    串.insert(串.end(), 组.变化.begin(), 组.变化.end());
                    下一.尾 = 盘.写完整帧(文件族::日志, 组.根->序, {}, 串);
                    新帧.push_back(下一.尾);
                    下一.已存 = 组.根->序;
                    未入点 += 下一.尾.长度;
                }
                盘.刷新并核实();
                for (auto& 位 : 新帧) 盘.读完整帧(位);
                切换生效记录(std::move(下一));
                // 在存储通道按不可跳过的组序交接。准备失败及重放的私有根永不入册。
                for (auto& 组 : 批) {
                    if (!最近 || 进一(最近->序) != 组.根->序 ||
                        !在途根.try_emplace(最近->序, 最近).second) throw 结论::内部不一致;
                    树.回收页(组.退出, 组.根->序);
                    最近 = std::move(组.根);
                }
            }
            // 按本批大小增量清理。长读阻挡前沿时也继续检查后面的已退根。
            // 仅剔除最后一个强引用已经退出的根；未及时剔除只会推迟复用。
            for (std::size_t 次 = 0; 次 < 批.size() + 4 && !在途根.empty(); ++次) {
                auto 位 = 在途根.upper_bound(检查位置);
                if (位 == 在途根.end()) 位 = 在途根.begin();
                检查位置 = 位->first;
                if (位->second.expired()) 在途根.erase(位);
            }
            auto 安全 = (std::min)(生效.检查界, 上槽检查界);
            if (!在途根.empty()) 安全 = (std::min)(安全, 在途根.begin()->first);
            const bool 积压 = 盘.回收页(安全);
            // 转移节点不重新分配；退场根的析构排在队门外。
            decltype(待检查) 完成检查;
            {
                std::lock_guard 锁(队门);
                回收受阻 = 积压 && 安全 < 生效.已存;
                已预留 = 生效.排他界;
                连续 = 生效.已存;
                已检查 = 生效.检查界;
                已核收 = 生效.已核收;
                for (auto& 组 : 批) { 占字节 -= 组.字节; --占组; }
                while (!待检查.empty() && 待检查.begin()->first <= 已检查)
                    完成检查.insert(待检查.extract(待检查.begin()));
                if (待检查.empty() && 连续 > 已检查 && (未入点 >= (256ull << 20) || 树.预算->待落页量.load() >= 树.预算->限额 / 3 * 2)) {
                    待检查.try_emplace(连续, 最近);
                }
            }
            完成.notify_all();
        }
    } catch (结论 错) { 失败 = 错; }
    catch (...) { 失败 = 结论::保存故障; }
    {
        std::lock_guard 锁(队门);
        故障 = 失败;
        停门 = true;
    }
    完成.notify_all();
}

void 存储器::切换生效记录(生效记录 下一) {
    下一.序 = 进一(生效.序);
    下一.前序 = 当前摘要;
    if (生效.序 != 稳定码{} && !连续描述(生效, 下一, 当前摘要)) throw 结论::内部不一致;
    const auto 槽 = 1 - 当前槽;
    auto 数据 = 写描述(下一);
    auto 和 = 介质::摘要(数据);
    盘.写完整帧(槽, 0, 数据);
    try { 盘.写完整帧(槽, 1, 数据); }
    catch (...) { throw 结论::提交未定; }
    // 两份生效副本都已独读。下一次轮换前仍须为原当前槽保留全部恢复材料。
    上槽检查界 = 生效.检查界;
    生效 = std::move(下一);
    当前槽 = 槽;
    当前摘要 = 和;
}

bool 存储器::等待保存(const 稳定码& 目标, std::optional<std::uint64_t> 毫秒) {
    std::unique_lock 锁(队门);
    if (故障 != 结论{}) throw 故障;
    if (连续 >= 目标) return true;
    if (毫秒 && *毫秒 > static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
        时钟::time_point::max() - 时钟::now()).count())) throw 结论::入口非法;
    auto 位 = 屏障.insert(目标);
    压力 = true;
    通知.notify_one();
    auto 到达 = [&] { return 连续 >= 目标 || 故障 != 结论{}; };
    if (毫秒) 完成.wait_for(锁, std::chrono::milliseconds(*毫秒), 到达);
    else 完成.wait(锁, 到达);
    屏障.erase(位);
    if (故障 != 结论{}) throw 故障;
    return 连续 >= 目标;
}

void 存储器::写检查点(const 根引& 固定根) {
    auto 目标 = 固定根->序;
    std::unique_lock 锁(队门);
    if (故障 != 结论{}) throw 故障;
    if (已检查 >= 目标) return;
    待检查.try_emplace(目标, 固定根);
    压力 = true;
    通知.notify_one();
    完成.wait(锁, [&] { return 已检查 >= 目标 || 故障 != 结论{}; });
    if (故障 != 结论{}) throw 故障;
}
void 存储器::写检查点(const 根引& 根, const 帧位& 尾, const 帧位& 顶) {
    字节串 内容;
    介质::写定位(内容, 顶);
    介质::写定位(内容, 尾);
    auto 下一 = 生效;
    下一.检查界 = 根->序;
    下一.清单 = 盘.写完整帧(文件族::清单, 根->序, {}, 内容);
    盘.刷新并核实();
    if (盘.读完整帧(下一.清单) != 内容) throw 结论::保存故障;
    切换生效记录(std::move(下一));
}

void 存储器::打开与重建(const 打开请求& 输入) {
    盘.领取独占(输入);
    if (输入.用途 == 意图::首建) {
        生效.排他界 = 进一({});
        写检查点(树.当前, {}, {});
        return;
    }
    auto [记录, 槽] = 读生效(盘);
    if (!记录.已核收) throw 结论::材料不完整;
    生效 = 记录;
    当前槽 = 槽;
    当前摘要 = 介质::摘要(写描述(生效));
    auto 核恢复点 = [&](const 生效记录& 依据, bool 安装) {
        auto 清单 = 盘.读完整帧(依据.清单);
        字节段 材料(清单);
        auto 顶 = 介质::读定位(材料);
        auto 检查尾 = 介质::读定位(材料);
        if (!材料.empty() || 顶.组 > 依据.检查界 || 检查尾.组 != 依据.检查界 ||
            检查尾.族 != (依据.检查界 == 稳定码{} ? 文件族{} : 文件族::日志)) throw 结论::恢复证据冲突;
        if (检查尾.族 == 文件族::日志) 盘.读完整帧(检查尾);
        auto 根 = 树.定位页(顶, 依据.检查界);
        核全根(根, 依据.排他界);
        // 只回溯有效生效记录所指的连续尾部，绝不探测其后物理字节作为新事实。
        std::vector<帧位> 反序;
        auto 位 = 依据.尾;
        while (位.组 > 依据.检查界) {
            if (位.族 != 文件族::日志 || 位.帧序 != 稳定码{}) throw 结论::恢复证据冲突;
            反序.push_back(位);
            auto 帧 = 盘.读完整帧(位);
            字节段 读(帧);
            auto 前 = 介质::读定位(读);
            if (进一(前.组) != 位.组) throw 结论::恢复证据冲突;
            位 = 前;
        }
        if (位 != 检查尾) throw 结论::恢复证据冲突;
        while (!反序.empty()) {
            const auto& 定位 = 反序.back();
            auto 帧 = 盘.读完整帧(定位);
            字节段 读(帧);
            if (介质::读定位(读) != 位) throw 结论::恢复证据冲突;
            auto 组 = 变化读入(根, 读, 依据.排他界);
            std::vector<页引> 退出;
            根 = 树.构造变化页(根, 组, 安装 ? &退出 : nullptr);
            if (根->序 != 定位.组) throw 结论::恢复证据冲突;
            // 当前重放可能多次在压力下落页。只登记已被下一组取代的本会话页，
            // 上次启动的段没有本会话原句柄，介质不会把它们纳入复用。
            if (安装) 树.回收页(退出, 根->序);
            auto 核节点 = [&](const 稳定码& 码) {
                auto 点 = 页树::定位页(根, 码);
                if (!点 || !std::holds_alternative<节点>(*点)) throw 结论::恢复证据冲突;
            };
            for (const auto& 变 : 组) {
                if (!变.新) {
                    if (auto* 删 = std::get_if<节点>(变.旧.get()))
                        if (页树::流式核对(根, 删->编码)) throw 结论::恢复证据冲突;
                } else if (auto* 边 = std::get_if<外部关系>(变.新.get())) {
                    核节点(边->源);
                    核节点(边->目标);
                } else if (auto* 字段 = std::get_if<字段关系>(变.新.get())) {
                    核节点(字段->宿主);
                    核节点(字段->键);
                    if (auto* 指 = std::get_if<稳定码>(&字段->内容)) 核节点(*指);
                }
            }
            位 = 定位;
            if (安装) 未入点 += 定位.长度;
            反序.pop_back();
            if (树.预算->待落页量.load() >= 树.预算->限额 / 3 * 2) {
                while (!树.构造变化页(根, 32)) {}
            }
        }
        if (根->序 != 依据.已存) throw 结论::恢复证据冲突;
        if (依据.已存 != 依据.检查界) 核全根(根, 依据.排他界);
        if (安装) 树.当前 = std::move(根);
    };
    auto 旧槽 = 盘.读完整帧(1-当前槽, 1);
    if (!旧槽.empty()) {
        auto 旧 = 读描述(旧槽);
        if (旧.清单 != 生效.清单 || 旧.尾 != 生效.尾) {
            核恢复点(旧, false);
            盘.回收页();
        }
        上槽检查界 = 旧.检查界;
    }
    核恢复点(生效, true);
}

void 存储器::核收与收尾(bool 核收) {
    std::unique_lock 锁(队门);
    if (故障 != 结论{}) throw 故障;
    if (核收) {
        if (!已核收) {
            请求核收 = true;
            通知.notify_one();
            完成.wait(锁, [&] { return 已核收 || 故障 != 结论{}; });
        }
        if (故障 != 结论{}) throw 故障;
    } else {
        if (占组 || !待写.empty() || 连续 != 已检查) throw 结论::内部不一致;
        收工 = true;
        锁.unlock();
        通知.notify_one();
        if (工作者.joinable()) 工作者.join();
    }
}
}
