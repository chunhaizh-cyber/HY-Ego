#include "基础数据集.持久格式.h"
#include "基础数据集.持久存储.h"
#include "日志系统.h"
#include "容错检查.h"

#include <algorithm>
#include <winerror.h>
#include <bit>
#include <limits>
#include <mutex>
#include <stdexcept>
#include <system_error>
#include <type_traits>

namespace 海中鱼巣 {
namespace {
using namespace 持久存储;
using 存储状态 = 数据集存储状态;
using 存储阶段 = 数据集存储阶段;
using 字节段 = std::span<const std::uint8_t>;

enum class 载体 : std::uint8_t { 头 = 1, 快照, 日志, 事务 };
enum class 表种 : std::uint8_t { 节点 = 1, 关系, 字段 };
enum class 变更 : std::uint8_t { 建立 = 1, 删除, 更新 };
enum class 值种 : std::uint8_t { 引用 = 1, 整数, 整数组, 无符号组, 字节串 };
constexpr std::array<std::uint8_t, 8> 文件魔数{'H','Y','D','A','T','A','L','1'};
constexpr std::uint32_t 格式号 = 1;
constexpr std::uint64_t 空头上限 = 4096;

void 要求(bool 条件, 存储状态 状态 = 存储状态::资料损坏) {
    if (!条件) throw 状态;
}

struct 写端 final {
    字节组& 数据;
    void 单字(std::uint8_t 值) { 数据.push_back(值); }
    void 原文(字节段 段) {
        if (!段.empty()) 数据.insert(数据.end(),段.begin(),段.end());
    }
    void 无符号(std::uint64_t 值, unsigned 宽 = 8) {
        for (unsigned 位 = 0; 位 < 宽; ++位) {
            单字(static_cast<std::uint8_t>(值));
            值 >>= 8;
        }
    }
    void 整数(std::int64_t 值) { 无符号(std::bit_cast<std::uint64_t>(值)); }
    void 编码(稳定编码 码) { 无符号(码.值); }
    void 写(const 基础节点& 节点) { 编码(节点.编码); }
    void 写(const 基础外部关系& 边) {
        编码(边.编码); 编码(边.源节点); 编码(边.目标节点);
        单字(static_cast<std::uint8_t>(边.类型)); 整数(边.角色或顺序);
    }
    void 写(const 基础字段关系& 字段) {
        编码(字段.编码); 编码(字段.所属节点); 编码(字段.字段节点);
        if (auto 引用 = std::get_if<稳定编码>(&字段.内容)) {
            单字(static_cast<std::uint8_t>(值种::引用)); 编码(*引用);
            return;
        }
        const auto& 材料 = std::get<基础值>(字段.内容).材料;
        if (auto 数 = std::get_if<std::int64_t>(&材料)) {
            单字(static_cast<std::uint8_t>(值种::整数)); 整数(*数);
        } else if (auto 组 = std::get_if<std::vector<std::int64_t>>(&材料)) {
            单字(static_cast<std::uint8_t>(值种::整数组)); 无符号(组->size());
            for (auto 值 : *组) 整数(值);
        } else if (auto 号组 = std::get_if<std::vector<std::uint64_t>>(&材料)) {
            单字(static_cast<std::uint8_t>(值种::无符号组)); 无符号(号组->size());
            for (auto 值 : *号组) 无符号(值);
        } else {
            const auto& 串 = std::get<std::string>(材料);
            单字(static_cast<std::uint8_t>(值种::字节串)); 无符号(串.size());
            原文({reinterpret_cast<const std::uint8_t*>(串.data()), 串.size()});
        }
    }
};

struct 读端 final {
    字节段 数据;
    std::size_t 位置 = 0;
    std::size_t 余量() const { return 数据.size() - 位置; }
    void 读完() const { 要求(余量() == 0); }
    字节段 取(std::uint64_t 长) {
        要求(长 <= 余量());
        auto 段 = 数据.subspan(位置,static_cast<std::size_t>(长));
        位置 += 段.size();
        return 段;
    }
    std::uint8_t 单字() { return 取(1).front(); }
    std::uint64_t 无符号(unsigned 宽 = 8) {
        const auto 段 = 取(宽);
        std::uint64_t 值 = 0;
        for (auto 字 = 段.rbegin(); 字 != 段.rend(); ++字) 值 = (值 << 8) | *字;
        return 值;
    }
    std::int64_t 整数() { return std::bit_cast<std::int64_t>(无符号()); }
    std::size_t 数量(std::size_t 最小宽) {
        const auto 数 = 无符号();
        要求(数 <= 余量() / 最小宽);
        return static_cast<std::size_t>(数);
    }
    template<class 定长> 定长 定长项() {
        定长 值{};
        const auto 段 = 取(值.size());
        std::copy(段.begin(), 段.end(), 值.begin());
        return 值;
    }
    稳定编码 编码() {
        const auto 码 = 无符号();
        要求(码 != 0);
        return {码};
    }
    基础节点 读(基础节点*) { return {编码()}; }
    基础外部关系 读(基础外部关系*) {
        基础外部关系 边{编码(),编码(),编码(),static_cast<基础外部关系类型>(单字()),整数()};
        要求(边.类型 == 基础外部关系类型::父子 || 边.类型 == 基础外部关系类型::兄弟);
        return 边;
    }
    基础字段关系 读(基础字段关系*) {
        基础字段关系 字段{编码(),编码(),编码(),{}};
        switch (static_cast<值种>(单字())) {
        case 值种::引用: 字段.内容 = 编码(); break;
        case 值种::整数: 字段.内容 = 基础值{整数()}; break;
        case 值种::整数组: {
            std::vector<std::int64_t> 组(数量(8));
            for (auto& 值 : 组) 值 = 整数();
            字段.内容 = 基础值{std::move(组)}; break;
        }
        case 值种::无符号组: {
            std::vector<std::uint64_t> 组(数量(8));
            for (auto& 值 : 组) 值 = 无符号();
            字段.内容 = 基础值{std::move(组)}; break;
        }
        case 值种::字节串: {
            const auto 段 = 取(无符号());
            字段.内容 = 基础值{std::string(段.begin(),段.end())}; break;
        }
        default: throw 存储状态::资料损坏;
        }
        return 字段;
    }
};

template<class 项>
摘要值 记录摘要(const 项& 值) {
    字节组 字节;
    写端{字节}.写(值);
    return 摘要(字节);
}
template<class 项>
void 写变更(字节组& 字节,表种 表,const 项* 前,const 项* 后) {
    写端 写{字节};
    要求((前 || 后) && (!前 || !后 || 前->编码 == 后->编码),存储状态::结构冲突);
    写.单字(static_cast<std::uint8_t>(表));
    写.单字(static_cast<std::uint8_t>(!前 ? 变更::建立 : !后 ? 变更::删除 : 变更::更新));
    写.编码(前 ? 前->编码 : 后->编码);
    if (前) 写.原文(记录摘要(*前));
    if (后) 写.写(*后);
}

// 每个文件和事务帧独立封装。文件偏移及摘要链不作为业务事实代次。
字节组 封装(载体 类别,const 文件标识& 库,const 文件标识& 文件,字节段 内容) {
    字节组 结果;
    写端 写{结果};
    写.原文(文件魔数); 写.单字(static_cast<std::uint8_t>(类别)); 写.无符号(格式号,4);
    写.原文(库); 写.原文(文件); 写.无符号(内容.size()); 写.原文(内容);
    写.原文(摘要(结果));
    return 结果;
}
读端 解包(读端& 源,载体 类别,const 文件标识& 库,const 文件标识& 文件) {
    auto 开始 = 源.位置;
    要求(源.定长项<std::array<std::uint8_t, 8>>() == 文件魔数);
    要求(源.单字() == static_cast<std::uint8_t>(类别) && 源.无符号(4) == 格式号);
    要求(源.定长项<文件标识>() == 库 && 源.定长项<文件标识>() == 文件,存储状态::身份不符);
    auto 内容 = 源.取(源.无符号());
    auto 核对 = 摘要(源.数据.subspan(开始, 源.位置 - 开始));
    要求(源.定长项<摘要值>() == 核对);
    return {内容};
}

struct 存储头 final {
    文件标识 库{}, 快照{}, 日志{};
    std::uint64_t 快照长度 = 0, 界 = 0, 预留界 = 1;
    摘要值 快照摘要{}, 末帧{};
    bool 已核收 = false;
    字节组 编成() const {
        字节组 内容;
        写端 写{内容};
        写.单字(已核收); 写.原文(快照); 写.无符号(快照长度); 写.原文(快照摘要);
        写.原文(日志); 写.无符号(界); 写.原文(末帧); 写.无符号(预留界);
        return 封装(载体::头,库,库,内容);
    }
    void 解析(字节段 字节) {
        读端 源{字节};
        auto 内容 = 解包(源,载体::头,库,库);
        源.读完();
        const auto 位 = 内容.单字();
        要求(位 < 2); 已核收 = 位 != 0;
        快照 = 内容.定长项<文件标识>(); 快照长度 = 内容.无符号();
        快照摘要 = 内容.定长项<摘要值>();
        日志 = 内容.定长项<文件标识>(); 界 = 内容.无符号();
        末帧 = 内容.定长项<摘要值>(); 预留界 = 内容.无符号();
        内容.读完();
        要求(快照 != 文件标识{} && 日志 != 文件标识{} && 快照 != 日志 && 预留界);
    }
};

数据集存储结果 捕获失败(数据集存储结果 结果,bool 未定) noexcept {
    try { throw; }
    catch (存储状态 状态) { 结果.状态 = 状态; }
    catch (const std::system_error& 异常) {
        结果.系统错误 = 异常.code().value();
        结果.状态 = 存储状态::资源失败;
        if (异常.code().category() == std::system_category()) {
            switch (结果.系统错误) {
            case ERROR_FILE_NOT_FOUND: case ERROR_PATH_NOT_FOUND: case ERROR_HANDLE_EOF:
            case ERROR_INVALID_DATA: case ERROR_CRC:
                结果.状态 = 存储状态::资料损坏; break;
            case ERROR_ALREADY_EXISTS: case ERROR_FILE_EXISTS: case ERROR_INVALID_NAME:
            case ERROR_SHARING_VIOLATION: case ERROR_ACCESS_DENIED: case ERROR_NOT_SUPPORTED:
            case ERROR_INVALID_PARAMETER: case ERROR_BAD_PATHNAME:
                结果.状态 = 存储状态::入口拒绝; break;
            }
        }
    }
    catch (const std::bad_alloc&) { 结果.状态 = 存储状态::资源失败; }
    catch (const std::length_error&) { 结果.状态 = 存储状态::资源失败; }
    catch (...) { 结果.状态 = 存储状态::结构冲突; }
    if (未定) 结果.状态 = 存储状态::提交未定;
    结果.可重试 = 结果.状态 == 存储状态::资源失败;
    return 结果;
}
} // namespace

void 基础数据集::结构写集::收集(const 基础节点* 前,const 基础节点* 后) {
    写变更(字节,表种::节点,前,后); ++条数;
}
void 基础数据集::结构写集::收集(const 基础外部关系* 前,const 基础外部关系* 后) {
    写变更(字节,表种::关系,前,后); ++条数;
}
void 基础数据集::结构写集::收集(const 基础字段关系* 前,const 基础字段关系* 后) {
    写变更(字节,表种::字段,前,后); ++条数;
}

struct 基础数据集::持久会话 final {
    持久存储::目录租约 目录;
    存储头 头;
    std::uint64_t 容量, 间隔;
    bool 可能已切换 = false;
    bool 须换段 = false;
    bool 本次已核收 = false;
    bool 待内存交付 = false;
    void 核验可写() const {
        if (头.已核收 && !本次已核收)
            throw 恢复期间拒绝写入{};
    }
    // 细粒度入口可能已取号但尚未发表。切段快照必须对应写集之前的三表。
    std::uint64_t 已交付下一号 = 1;
    explicit 持久会话(const 数据集打开请求& 请求)
        : 目录(请求.绝对目录,请求.意图 == 数据集打开意图::首建),
          容量(请求.文件字节上限),间隔(请求.检查点间隔字节) {}

    void 切换(const 存储头& 新头,bool 首建 = false) {
        auto 字节 = 新头.编成();
        调试内部::筹办计时::落盘计时 发布头耗时;
        目录.发布头(字节,首建,可能已切换);
        头 = 新头;
        可能已切换 = false;
    }
    void 预留(std::uint64_t 界) {
        if (界 <= 头.预留界) return;
        auto 新头 = 头;
        constexpr auto 最大 = (std::numeric_limits<std::uint64_t>::max)();
        新头.预留界 = (std::max)(界,头.预留界 + (std::min<std::uint64_t>)(4096,最大 - 头.预留界));
        切换(新头);
    }

    // 仅操作尚未安装的候选。类型分支由物理表种决定。
    template<class 表>
    static void 加入(基础数据集& 集,表& 目标,typename 表::mapped_type 行) {
        const auto 码 = 行.编码.值;
        要求(!集.节点_.contains(码) && !集.外部关系_.contains(码) && !集.字段关系_.contains(码));
        if constexpr (std::is_same_v<typename 表::mapped_type,基础节点>) 目标.emplace(码,行);
        else if constexpr (std::is_same_v<typename 表::mapped_type,基础外部关系>) 集.插入关系已加锁(行);
        else 集.插入字段已加锁(std::move(行));
    }
    template<class 表>
    static void 解表(基础数据集& 集,读端& 读,表& 目标,std::size_t 最小行宽) {
        const auto 条数 = 读.数量(最小行宽);
        要求(条数 <= 目标.max_size(),存储状态::资源失败);
        std::uint64_t 上一 = 0;
        for (std::size_t 行号 = 0; 行号 < 条数; ++行号) {
            auto 行 = 读.读(static_cast<typename 表::mapped_type*>(nullptr));
            要求(行.编码.值 > 上一 && 行.编码.值 < 集.下一个编码_);
            上一 = 行.编码.值;
            加入(集,目标,std::move(行));
        }
    }
    template<class 表>
    static void 应用一项(基础数据集& 集,读端& 读,表& 目标,变更 操作,
        稳定编码 编码,std::uint64_t 下界,std::uint64_t 上界) {
        using 项 = typename 表::mapped_type;
        if (操作 == 变更::建立) {
            要求(编码.值 >= 下界 && 编码.值 < 上界);
        } else {
            要求(操作 == 变更::删除 || (操作 == 变更::更新 && !std::is_same_v<项,基础节点>));
            auto 位置 = 目标.find(编码.值);
            要求(位置 != 目标.end() && 记录摘要(位置->second) == 读.定长项<摘要值>());
            if constexpr (std::is_same_v<项,基础节点>) 目标.erase(位置);
            else if constexpr (std::is_same_v<项,基础外部关系>) 集.删除关系已加锁(位置->second);
            else 集.删除字段已加锁(位置->second);
        }
        if (操作 != 变更::删除) {
            auto 行 = 读.读(static_cast<项*>(nullptr));
            要求(行.编码 == 编码);
            加入(集,目标,std::move(行));
        }
    }
    static void 核闭包(const 基础数据集& 集,std::uint64_t 码) {
        if (auto 边 = 集.外部关系_.find(码); 边 != 集.外部关系_.end()) {
            要求(集.节点存在(边->second.源节点) && 集.节点存在(边->second.目标节点));
        } else if (auto 字段 = 集.字段关系_.find(码); 字段 != 集.字段关系_.end()) {
            const auto& 行 = 字段->second;
            要求(集.节点存在(行.所属节点) && 集.节点存在(行.字段节点));
            if (auto 引用 = std::get_if<稳定编码>(&行.内容)) 要求(集.节点存在(*引用));
        } else if (!集.节点_.contains(码)) {
            要求(!集.节点被引用({码}));
        }
    }
    void 回放(基础数据集& 集,读端 读,std::uint64_t& 预留界) const {
        const auto 新界 = 读.无符号();
        const auto 下一 = 读.无符号();
        要求(新界 >= 预留界 && 新界 <= 头.预留界 && 下一 >= 集.下一个编码_ && 下一 <= 新界);
        const auto 条数 = 读.数量(10);
        要求(条数 != 0);
        std::set<std::uint64_t> 已见;
        for (std::size_t 序 = 0; 序 < 条数; ++序) {
            const auto 表 = static_cast<表种>(读.单字());
            const auto 动作 = static_cast<变更>(读.单字());
            const auto 码 = 读.编码();
            要求(已见.insert(码.值).second);
            switch (表) {
            case 表种::节点: 应用一项(集,读,集.节点_,动作,码,集.下一个编码_,下一); break;
            case 表种::关系: 应用一项(集,读,集.外部关系_,动作,码,集.下一个编码_,下一); break;
            case 表种::字段: 应用一项(集,读,集.字段关系_,动作,码,集.下一个编码_,下一); break;
            default: throw 存储状态::资料损坏;
            }
        }
        读.读完();
        for (auto 码 : 已见) 核闭包(集,码);
        集.下一个编码_ = 下一;
        预留界 = 新界;
    }

    void 读快照(基础数据集& 集,const 存储头& 来源,std::uint64_t& 预留界) {
        要求(来源.快照长度 <= 容量,存储状态::资源失败);
        const auto 内容 = 目录.读取(文件名(true,来源.快照),来源.快照长度);
        要求(内容.size() == 来源.快照长度 && 摘要(内容) == 来源.快照摘要);
        读端 文件{内容};
        auto 读 = 解包(文件,载体::快照,来源.库,来源.快照);
        文件.读完();
        预留界 = 读.无符号();
        集.下一个编码_ = 读.无符号();
        要求(集.下一个编码_ && 集.下一个编码_ <= 预留界 && 预留界 <= 来源.预留界);
        解表(集,读,集.节点_,8);
        解表(集,读,集.外部关系_,33);
        解表(集,读,集.字段关系_,33);
        读.读完();
        for (const auto& 项 : 集.外部关系_) 核闭包(集,项.first);
        for (const auto& 项 : 集.字段关系_) 核闭包(集,项.first);
    }
    void 恢复(基础数据集& 集,数据集存储结果& 结果) {
        结果.阶段 = 存储阶段::存储头;
        头.解析(目录.读取(L"CURRENT",空头上限));
        结果.阶段 = 存储阶段::快照;
        std::uint64_t 预留界 = 0;
        读快照(集,头,预留界);
        结果.阶段 = 存储阶段::增量;
        const auto 名 = 文件名(false,头.日志);
        要求(头.界 <= 容量,存储状态::资源失败);
        const auto 文件 = 目录.读取(名,头.界,&须换段);
        读端 源{文件};
        auto 首部 = 解包(源,载体::日志,头.库,头.日志);
        要求(首部.定长项<文件标识>() == 头.快照 && 首部.定长项<摘要值>() == 头.快照摘要);
        首部.读完();
        auto 前摘要 = 摘要(源.数据.first(源.位置));
        while (源.余量()) {
            const auto 起点 = 源.位置;
            结果.文件位置 = 起点;
            auto 帧 = 解包(源,载体::事务,头.库,头.日志);
            要求(帧.无符号() == 起点 && 帧.定长项<摘要值>() == 前摘要);
            回放(集,帧,预留界);
            前摘要 = 摘要(源.数据.subspan(起点,源.位置 - 起点));
        }
        要求(前摘要 == 头.末帧);
        结果.阶段 = 存储阶段::索引;
        集.准备恢复索引();
        已交付下一号 = 集.下一个编码_ = 头.预留界;
    }

    void 检查点(const 基础数据集& 集,bool 首建 = false) {
        auto 新头 = 头;
        新头.快照 = 新标识(); 新头.日志 = 新标识();
        要求(新头.快照 != 新头.日志 && 新头.快照 != 文件标识{} && 新头.日志 != 文件标识{});
        {
            字节组 正文;
            写端 写{正文};
            写.无符号(头.预留界); 写.无符号(已交付下一号);
            const auto 写表 = [&](const auto& 表) {
                写.无符号(表.size());
                for (const auto& 项 : 表) {
                    写.写(项.second);
                    要求(正文.size() <= 容量,存储状态::资源失败);
                }
            };
            写表(集.节点_); 写表(集.外部关系_); 写表(集.字段关系_);
            const auto 文件 = 封装(载体::快照,新头.库,新头.快照,正文);
            要求(文件.size() <= 容量,存储状态::资源失败);
            新头.快照长度 = 文件.size();
            新头.快照摘要 = 摘要(文件);
            目录.新建(文件名(true,新头.快照),文件);
        }
        字节组 绑定;
        写端 写{绑定};
        写.原文(新头.快照); 写.原文(新头.快照摘要);
        const auto 日志 = 封装(载体::日志,新头.库,新头.日志,绑定);
        新头.界 = 日志.size(); 新头.末帧 = 摘要(日志);
        const auto 名 = 文件名(false,新头.日志);
        目录.新建(名,日志);
        要求(目录.读取(名,容量) == 日志);
        基础数据集 核验;
        std::uint64_t 界 = 0;
        读快照(核验,新头,界);
        核验.准备恢复索引();
        要求(界 == 头.预留界 && 核验.下一个编码_ == 已交付下一号
            && 核验.节点_ == 集.节点_ && 核验.字段关系_ == 集.字段关系_ && 核验.外部关系_ == 集.外部关系_
            && 核验.源关系索引_ == 集.源关系索引_ && 核验.目标关系索引_ == 集.目标关系索引_
            && 核验.所属字段索引_ == 集.所属字段索引_ && 核验.目标字段索引_ == 集.目标字段索引_
            && 核验.字段节点索引_ == 集.字段节点索引_ && 核验.入向字段索引_ == 集.入向字段索引_,存储状态::结构冲突);
        切换(新头,首建);
        须换段 = false;
    }

    void 写入(const 基础数据集& 集,const 结构写集& 写集,std::uint64_t 下一) {
        预留(下一);
        // R177：普通运行暂缓逐笔增量。预留界仍先耐久，检查点按本次交付号写完整三表。
        // 调用方仍在独占区内完成内存发布，失败由写入守卫停门。
        if (本次已核收) {
            已交付下一号 = 下一;
            return;
        }
        if (须换段 || 头.界 >= 间隔 || 头.界 > 容量 - (std::min)(容量,写集.字节.size() + std::uint64_t{256}))
            检查点(集);
        字节组 正文;
        写端 写{正文};
        写.无符号(头.界); 写.原文(头.末帧);
        写.无符号(头.预留界); 写.无符号(下一); 写.无符号(写集.条数);
        写.原文(写集.字节);
        const auto 帧 = 封装(载体::事务,头.库,头.日志,正文);
        要求(帧.size() <= 容量 - 头.界,存储状态::资源失败);
        auto 新头 = 头;
        新头.末帧 = 摘要(帧); 新头.界 += 帧.size();
        须换段 = true;
        目录.追加(文件名(false,头.日志),头.界,帧);
        切换(新头);
        已交付下一号 = 下一;
        须换段 = false;
    }
};

void 基础数据集::准备恢复索引() {
    // 插入时已由原索引函数建好六组。由主表逐键反查，再以基数排除多余项。
    std::size_t 引用数 = 0;
    for (const auto& [码,行] : 字段关系_) {
        持久会话::核闭包(*this,码);
        要求(所属字段索引_.contains({行.所属节点.值,行.字段节点.值,码})
            && 字段节点索引_.contains({行.字段节点.值,码}));
        if (auto 引用 = std::get_if<稳定编码>(&行.内容)) {
            ++引用数;
            要求(目标字段索引_.contains({行.字段节点.值,引用->值,码})
                && 入向字段索引_.contains({引用->值,码}));
        }
    }
    for (const auto& [码,行] : 外部关系_) {
        持久会话::核闭包(*this,码);
        const auto 类别 = static_cast<std::uint64_t>(行.类型);
        要求(源关系索引_.contains({行.源节点.值,类别,码})
            && 目标关系索引_.contains({行.目标节点.值,类别,码}));
    }
    要求(所属字段索引_.size() == 字段关系_.size() && 字段节点索引_.size() == 字段关系_.size()
        && 目标字段索引_.size() == 引用数 && 入向字段索引_.size() == 引用数
        && 源关系索引_.size() == 外部关系_.size() && 目标关系索引_.size() == 外部关系_.size());
}
void 基础数据集::安装恢复候选已加锁(基础数据集& 候选) noexcept {
    下一个编码_ = 候选.下一个编码_;
    节点_.swap(候选.节点_); 外部关系_.swap(候选.外部关系_); 字段关系_.swap(候选.字段关系_);
    源关系索引_.swap(候选.源关系索引_); 目标关系索引_.swap(候选.目标关系索引_);
    所属字段索引_.swap(候选.所属字段索引_); 目标字段索引_.swap(候选.目标字段索引_);
    入向字段索引_.swap(候选.入向字段索引_); 字段节点索引_.swap(候选.字段节点索引_);
    封存实例身份_.reset();
}
数据集打开结果 基础数据集::打开(const 数据集打开请求& 请求) noexcept {
    数据集打开结果 回执;
    std::shared_ptr<持久会话> 会话;
    try {
        std::unique_lock 锁(互斥_);
        const bool 首建 = 请求.意图 == 数据集打开意图::首建;
        if (持久_ || 禁止访问_ || 封存实例身份_ || 下一个编码_ != 1 || !节点_.empty()
            || !字段关系_.empty() || !外部关系_.empty()) return 回执;
        禁止访问_ = true; // 首次尝试打开失败后，绝不退回临时内存实例。
        if (请求.绝对目录.empty()
            || (!首建 && 请求.意图 != 数据集打开意图::重开)
            || 请求.预期标识 == 基础数据集标识{}
            || 请求.文件字节上限 < 空头上限 || !请求.检查点间隔字节
            || 请求.检查点间隔字节 >= 请求.文件字节上限) return 回执;
        回执.标识 = 请求.预期标识;
        回执.结果.阶段 = 存储阶段::目录;
        会话 = std::make_shared<持久会话>(请求);
        基础数据集 候选;
        会话->头.库 = 请求.预期标识;
        if (首建) {
            回执.结果.阶段 = 存储阶段::检查点;
            会话->检查点(候选,true);
        } else {
            // 开门前不改原链。若有未确认尾部，首次准许写入时再另换段。
            会话->恢复(候选,回执.结果);
        }
        安装恢复候选已加锁(候选);
        持久_ = std::move(会话);
        禁止访问_ = false;
        return {{存储状态::已完成,存储阶段::索引},持久_->头.库,持久_->头.已核收,持久_->头.预留界};
    } catch (...) {
        回执.结果 = 捕获失败(回执.结果,会话 && 会话->可能已切换);
        回执.结果.可重试 = false; // 保护现场，须由宿主另取全新实例重新准入。
        return 回执;
    }
}

数据集存储结果 基础数据集::核收首次引导() noexcept {
    数据集存储结果 结果{存储状态::入口拒绝,存储阶段::引导核收};
    std::unique_lock 锁(互斥_);
    if (!持久_ || 禁止访问_) return 结果;
    try {
        if (!持久_->头.已核收) {
            auto 新头 = 持久_->头;
            新头.已核收 = true;
            持久_->切换(新头);
        }
        持久_->本次已核收 = true; // 热重开只解除本进程的停写，不重复发表引导标志。
        结果.状态 = 存储状态::已完成;
        return 结果;
    } catch (...) {
        禁止访问_ = 持久_->可能已切换;
        return 捕获失败(结果,禁止访问_);
    }
}
数据集存储结果 基础数据集::形成检查点() noexcept {
    数据集存储结果 结果{存储状态::入口拒绝,存储阶段::检查点};
    std::unique_lock 锁(互斥_);
    if (!持久_ || 禁止访问_ || !持久_->本次已核收) return 结果;
    try {
        持久_->检查点(*this);
        结果.状态 = 存储状态::已完成;
        return 结果;
    } catch (...) {
        禁止访问_ = 持久_->可能已切换;
        return 捕获失败(结果,禁止访问_);
    }
}
数据集存储结果 基础数据集::关闭() noexcept {
    std::unique_lock 锁(互斥_);
    if (!持久_) return 关闭结果_;
    auto 会话 = std::move(持久_);
    const bool 正常 = !禁止访问_ && 会话->本次已核收;
    禁止访问_ = true;
    关闭结果_ = {会话->可能已切换 ? 存储状态::提交未定 : 存储状态::已完成,存储阶段::关闭};
    if (正常) {
        try { 会话->检查点(*this); }
        catch (...) {
            关闭结果_ = 捕获失败({存储状态::入口拒绝,存储阶段::检查点},会话->可能已切换);
        }
    }
    try { 会话->目录.关闭(); }
    catch (...) {
        if (关闭结果_.状态 == 存储状态::已完成)
            关闭结果_ = 捕获失败(关闭结果_,false);
    }
    关闭结果_.可重试 = false;
    return 关闭结果_;
}

void 基础数据集::核验可用已加锁() const noexcept {
    if (禁止访问_)
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"基础数据集",L"禁止访问打开失败、已停用或已关闭的数据集。");
}

基础数据集::写入守卫::~写入守卫() noexcept {
    if (!数据.持久_) return;
    const bool 异常退出 = std::uncaught_exceptions() > 原异常数;
    if (异常退出 && (数据.持久_->待内存交付 || 仅有布尔或编码)) {
        数据.禁止访问_ = true;
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"基础数据集写入交付",
            数据.持久_->待内存交付 ? L"写集准备完成后内存交付异常，禁止重试，须核实最后持久边界。"
                : L"持久写入发生异常，当前返回类型无法表达工程故障，禁止按普通拒绝处理。");
    }
    数据.持久_->待内存交付 = false;
}

void 基础数据集::预留编码已加锁(std::uint64_t 必需界) {
    if (!持久_) return;
    持久_->核验可写();
    if (必需界 <= 持久_->头.预留界) return;
    try { 持久_->预留(必需界); }
    catch (...) {
        if (持久_->可能已切换) {
            禁止访问_ = true;
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"预留编码",L"编码预留提交未定，须按原数据集重新核实。");
        }
        if (捕获失败({},false).状态 == 存储状态::资源失败) throw 持久写入资源失败{};
        throw;
    }
}
void 基础数据集::提交写集已加锁(const 结构写集& 写集,std::uint64_t 下一编码) {
    if (!持久_ || !写集.条数) return;
    持久_->核验可写();
    try {
        持久_->写入(*this,写集,下一编码);
        持久_->待内存交付 = true;
    }
    catch (...) {
        if (持久_->可能已切换) {
            禁止访问_ = true;
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"基础数据集持久提交",L"提交结果未定，禁止重试，须按原数据集重新核实。");
        }
        if (捕获失败({},false).状态 == 存储状态::资源失败) throw 持久写入资源失败{};
        throw;
    }
}
} // namespace 海中鱼巣
