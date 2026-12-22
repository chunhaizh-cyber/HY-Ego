#pragma once
#include <memory>
#include <functional>
#include <mutex>
#include <map>
#include <string>
#include "新_方法参数场景.h"
#include "语言分界.数据.h"
#include "方法问题反馈.数据.h"
#include "方法学习.数据.h"
#include "本能交互.运行接口.h"
#include "本能需求.运行接口.h"
#include "本能字段询问.运行接口.h"
#include "本能词条归类.运行接口.h"
#include "新_本能函数集.h"
#include "数据服务.词典材料类.h"
#include "数据服务.外设词典记录类.h"

namespace 海中鱼巣 {
class 新_语言类;
class 新_特征值类;
struct 新名称挂接概念解码结构;
struct 新特征值快照解码结构;
extern 稳定编码 模拟世界树根节点;
enum class 新模拟特征初值方式 : std::uint8_t { 常规输入=0, 复制准确=1, 复制未知=2, 概念构造未知=3 };
struct 新模拟执行主体输入 final {
    稳定编码 来源存在, 专属概念;
    std::vector<基础联合节点快照> 来源身份保护;
    std::uint32_t 同源存在输入=0;
};
struct 新模拟归类主体输入 final {
    稳定编码 来源存在, 专属概念;
    std::uint32_t 同源存在输入=0;
    基础只读预期 身份预期;
};
enum class 新模拟需求执行预检状态 : std::uint8_t { 已就绪=1, 规格未支持, 依赖未就绪, 前提已变化 };
struct 新模拟需求执行预检结果 final {
    新模拟需求执行预检状态 状态=新模拟需求执行预检状态::依赖未就绪;
    std::string 诊断;
};
struct 新模拟内容读取记录 final {
    std::uint8_t 类别=0;
    稳定编码 节点;
    std::vector<std::uint32_t> 参数位置组;
    std::variant<新模拟需求信息,服务要求理解信息,服务要求确认信息,
        新部分服务要求材料,新模拟语言场景信息,新特征信息,正式信息参数投影,新特征值信息> 投影;
    bool 动作前=true;
    // 仅归类样例使用：记录读取时同次归类回执是否已经取得。
    std::optional<bool> 归类结果已提交;
};
enum class 新模拟世界状态 : std::uint8_t { 已完成 = 1, 入口拒绝, 结构不一致, 资源失败, 定义前提已变化, 能力未支持 = 6, 需重新组织输入 = 7 };
struct 新模拟世界建立结果 final {
    新模拟世界状态 状态 = 新模拟世界状态::入口拒绝;
    std::optional<稳定编码> 场景节点;
};
// 只读来源，在本次样例建立前取得正式材料；不向样例交出现实写入权。
struct 新模拟语言范围样例来源 final {
    const 新_语言类& 语言;
    const 新_特征值类& 特征值;
    const 新_特征类& 特征;
    稳定编码 范围;
    std::optional<新分界定向学习输入> 定向输入;
};
struct 新模拟归类材料复制输入 final {
    稳定编码 来源材料, 来源词条;
    std::optional<稳定编码> 采用概念;
    新词典归类信息概念组 范围;
    std::uint32_t 目标词条参数 = 0;
    // 未提供与已知无普通名称分别表达。
    std::optional<std::vector<稳定编码>> 普通名称概念组;
    // 所有普通及指代名称所对应的概念；空组与未取得分别表达。
    std::optional<std::vector<稳定编码>> 全部名称概念组;
    friend bool operator==(const 新模拟归类材料复制输入& a,const 新模拟归类材料复制输入& b) {
        return a.来源材料 == b.来源材料 && a.来源词条 == b.来源词条 && a.采用概念 == b.采用概念
            && a.目标词条参数 == b.目标词条参数 && a.范围.材料范围 == b.范围.材料范围
            && a.范围.明确材料范围 == b.范围.明确材料范围 && a.范围.目标词条FT == b.范围.目标词条FT
            && a.范围.采用概念FT == b.范围.采用概念FT && a.普通名称概念组 == b.普通名称概念组
            && a.全部名称概念组 == b.全部名称概念组;
    }
};
struct 新模拟普通名称信息 final {
    稳定编码 概念节点,名称节点;
};
struct 新模拟有序参数输入 final {
    新方法有序参数规格 规格;
    std::uint32_t 所属存在参数=0;
    std::optional<新特征准确值> 值;
    std::optional<新特征值材料> 材料;
    std::uint32_t 同一参数=0;
    std::vector<std::uint32_t> 集合成员参数组;
    std::uint32_t 引用存在参数=0;
    // 仅复制来源映射元数据，绝不作为模拟图中的可写引用发布。
    std::optional<稳定编码> 来源存在;
    bool 复制上下文=false;
    std::vector<稳定编码> 来源任务成员组;
    // 调用期构造收窄，不改变本能首次定型的参数规格。
    std::optional<稳定编码> 构造存在概念;
    std::vector<std::uint32_t> 历史引用存在参数组;
    std::uint32_t 引用需求输入=0;
    新模拟特征初值方式 初值方式=新模拟特征初值方式::常规输入;
    std::optional<新模拟完整特征复制输入> 完整复制特征;
    std::uint32_t 所属语言场景输入=0, 引用语言场景输入=0;
    // 参数本体为本次图中的D，不是F.current引用。
    std::uint32_t 需求参数输入=0;
    // 正式W的不可变键及来源映射；发布localW时不写入来源W引用。
    std::optional<新词条信息> 复制词条;
    std::optional<新模拟归类材料复制输入> 复制归类材料;
    // 归类样例中正式来源特征的实际概念；不改变方法参数规格。
    std::optional<稳定编码> 复制特征概念;
};
struct 新模拟词典材料复制输入 final {
    新词典材料信息 材料;
    // 可以引用六参数之后的只读来源载体，不增加方法参数。
    std::uint32_t 来源存在输入=0;
};
struct 新模拟词典接收定位 final {
    稳定编码 场景, 说话者, 接收特征;
};
struct 新模拟场景事实输入 final {
    新方法初始场景事实限定 限定;
    新消息连接输入构成 构成;
};
struct 新模拟任务治理输入 final {
    新任务虚拟存在特征组 治理特征;
};
struct 新模拟输入事件 final {
    std::uint32_t 目标参数=0;
    std::int64_t 值=0;
};
struct 新模拟消息载荷输入 final {
    std::uint32_t 消息序号=0;
    std::string UTF8正文;
};
struct 新模拟消息方案输入 final {
    std::uint32_t 方案序号=0;
    std::vector<新模拟消息载荷输入> 消息组;
};

struct 新模拟任务成员读取 final {
    std::uint32_t 集合参数序号 = 0;
    新任务虚拟存在特征组 动作前;
};

struct 新模拟参数动作请求 final {
    std::uint32_t 主体位置=0, 目标存在位置=0, 目标特征位置=0;
};
struct 新模拟队列提交请求 final {
    std::uint32_t 窗口位置=0, 对端位置=0, 输出特征位置=0;
    稳定编码 动作{};
    std::string UTF8正文;
};

class 新模拟词典采用准备 final {
public:
    ~新模拟词典采用准备();
    新模拟词典采用准备(新模拟词典采用准备&&) noexcept;
    新模拟词典采用准备& operator=(新模拟词典采用准备&&) noexcept;
    新模拟词典采用准备(const 新模拟词典采用准备&)=delete;
    新模拟词典采用准备& operator=(const 新模拟词典采用准备&)=delete;
private:
    struct 实现;
    explicit 新模拟词典采用准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
    friend class 新_模拟世界类;
};
struct 新模拟词典采用准备结果 final {
    新词典材料操作状态 状态=新词典材料操作状态::输入拒绝;
    std::unique_ptr<新模拟词典采用准备> 准备;
    std::optional<新本能词典读取回执> 已有回执;
};
class 新词典结果参与准备;
struct 新词典结果参与准备结果;
class 动作方法定义只读提供者;
class 概念_动态类;
class 新_模拟世界类 final : public 新方法模拟运行接口,
    public 新本能交互运行接口, public 新方法隔离执行接口,
    public 新本能需求运行接口, public 正式信息参数读取接口,
    public 新本能字段询问运行接口, public 新词典材料场景读取接口,
    public 新词典隔离退出读取接口, public 新本能语言分界运行接口 {
public:
    explicit 新_模拟世界类(新_方法类&) noexcept;
    新_模拟世界类(新_方法类&,const 动作方法定义只读提供者&,新_动态类&,const 概念_动态类&) noexcept;
    新_模拟世界类(新_方法类&,const 动作方法定义只读提供者&,新_动态类&,const 概念_动态类&,
        const 新方法场景事实构成读取接口&) noexcept;
    ~新_模拟世界类();
    void 配置二次特征计算(const 新_二次特征类&);
    void 配置词典材料(词典材料类&);
    void 设置词典运行(std::shared_ptr<新本能词典运行接口>);
    新本能词典运行接口* 获取词典运行接口() noexcept override;
    std::optional<稳定编码> 读取本地词典材料组织() const noexcept;
    新状态强时间 读取当前模拟时间() const;
    void 配置词典接收(外设词典记录类&,新_特征值类&,概念_特征类&,稳定编码 接收FT);
    std::optional<新模拟词典接收定位> 读取本地词典接收定位() const noexcept;
    新词典查询发表结果 发表本地词典查询(const 新词典查询事实&) noexcept;
    新词典查询读取结果 续接本地词典查询(稳定编码) noexcept;
    新词典记录操作状态 读取本样例外设场景(稳定编码) const noexcept override;
    新词典材料场景读取结果 读取材料所属场景(稳定编码) const noexcept override;
    新词典材料读取结果 读取本地词典材料(稳定编码) const noexcept;
    新词典执行回执读取结果 读取调用词典回执(稳定编码 N) const noexcept;
    新模拟词典采用准备结果 准备调用词典采用(稳定编码 N) noexcept;
    新词典材料提交结果 提交调用词典采用(新模拟词典采用准备&) noexcept;
    新词典执行回执读取结果 完成调用词典采用(新模拟词典采用准备&) noexcept;
    void 取消调用词典采用准备(新模拟词典采用准备&) noexcept;
    新词典结果参与准备结果 准备调用词典材料参与(
        稳定编码 N,const 新词典执行结果来源&) noexcept;
    新词典结果参与准备结果 准备调用词典采用参与(
        稳定编码 N,稳定编码 Q,std::optional<稳定编码> 前状态) noexcept;
    新词典材料操作状态 记录调用词典未命中(
        稳定编码 N,const 新词典执行结果来源&) noexcept;
    新词典执行回执读取结果 续接调用词典变化(稳定编码 N) noexcept;
    void 配置需求执行读取(const 新_存在类&,const 概念_存在类&,
        const 概念_特征类&,const 概念_二次特征类&);
    void 设置字段询问语言(std::shared_ptr<const 新字段询问语言接口>,
        std::optional<新字段询问登记配置>);
    新本能字段询问运行接口* 获取字段询问运行接口() noexcept override;
    新字段询问材料读回 读取询问材料(const 方法参数场景&) const override;
    新字段询问文字结果 生成询问文字(const 新正式字段询问目标&) const override;
    稳定编码 建立输出动作(const 方法参数场景&,const 新字段询问材料&) override;
    新出站表达留档状态 留档出站具体表达(const 方法参数场景&,
        const 新字段询问材料&,稳定编码,const 新字段询问文字结果&) override;
    std::optional<新字段询问入列读回> 提交询问输出(const 方法参数场景&,
        const 新字段询问材料&,稳定编码,稳定编码,std::string_view) override;
    稳定编码 建立参数动作(const 方法参数场景&,const 新模拟参数动作请求&);
    新隔离提交结果 提交本地输出队列(const 方法参数场景&,const 新模拟队列提交请求&);
    新_模拟世界类(const 新_模拟世界类&) = delete;
    新_模拟世界类& operator=(const 新_模拟世界类&) = delete;
    新_模拟世界类(新_模拟世界类&&) = delete;
    新_模拟世界类& operator=(新_模拟世界类&&) = delete;

    新模拟世界建立结果 建立有序样例(稳定编码 M,
        const std::vector<新模拟有序参数输入>&,
        const std::vector<新模拟输入事件>&,
        const std::vector<新模拟任务治理输入>& 任务组 = {},
        const std::vector<新模拟场景事实输入>& 场景输入 = {},
        std::optional<稳定编码> 执行分支 = {},
        const std::optional<新模拟消息方案输入>& 消息输入 = {},
        const 新模拟需求输入图& 需求图 = {},
        const std::optional<新模拟执行主体输入>& 执行主体输入 = {},
        const std::vector<新模拟词典材料复制输入>& 词典材料输入 = {},
        const std::optional<新模拟归类主体输入>& 归类主体输入 = {},
        const std::optional<新模拟语言范围样例来源>& 语言范围来源 = {});
    新语言分界调用结果<新语言范围原文信息> 读取本地语言范围原文(稳定编码 R) const;
    新语言分界调用结果<新语言分界材料信息> 读取本地语言分界材料(稳定编码 节点) const;
    新本能语言分界运行接口* 获取语言分界运行接口() noexcept override;
    新本能函数本次条件结果对 运行语言片段分词(const 方法参数场景&) override;
    新本能函数本次条件结果对 运行词条准入(const 方法参数场景&) override;
    新模拟需求执行预检结果 预检需求执行(const 方法参数场景&) const;
    新本能需求运行接口* 获取需求运行接口() noexcept override;
    新本能需求材料读回 读取新需求材料(const 方法参数场景&) const override;
    新本能需求材料状态 复核新需求材料(const 方法参数场景&,const 新本能需求材料&) const override;
    稳定编码 开始本次需求动作(const 方法参数场景&) override;
    新本能需求发布读回 发布新需求(const 方法参数场景&,const 新本能需求材料&,稳定编码) override;
    新本能已发布需求核验结果 核验本次需求执行结果(
        const 方法参数场景&,稳定编码,const 新本能已发布需求结果&) const noexcept;
    新模拟需求读回 读取模拟需求(稳定编码) const override;
    正式信息参数读取结果 读取正式信息参数保护(稳定编码,稳定编码) const noexcept override;
    新模拟需求关联读回<服务要求理解信息> 读取模拟理解(稳定编码) const override;
    新模拟需求关联读回<服务要求确认信息> 读取模拟确认(稳定编码) const override;
    新模拟需求关联读回<新部分服务要求材料> 读取模拟要求(稳定编码) const override;
    新模拟需求关联读回<新模拟语言场景信息> 读取模拟语言场景(稳定编码) const override;
    std::optional<稳定编码> 读取模拟需求来源(稳定编码) const;
    std::vector<新模拟内容读取记录> 读取本次内容读取组() const;
    新模拟世界状态 判断关闭调用实读来源I64(稳定编码 调用,稳定编码 来源,bool 是特征,
        std::int64_t 值,稳定编码 单位,std::optional<bool>&,
        std::vector<基础联合节点快照>&) const noexcept;
    std::vector<稳定编码> 读取本地实例身份组() const;
    std::optional<新外设消息信息> 读取模拟消息(稳定编码 消息节点) const;
    std::vector<新外设消息信息> 读取模拟消息组(稳定编码 消息特征节点) const;
    新本能交互运行接口* 获取交互运行接口() noexcept override;
    新方法隔离执行接口* 获取隔离执行接口() noexcept override;
    新隔离调用身份 读取当前调用身份() const override;
    稳定编码 建立阶段动作(const 方法参数场景&,const 新隔离阶段动作请求&) override;
    新隔离提交结果 提交输出(const 方法参数场景&,const 新隔离输出请求&) override;
    新隔离推进状态 推进输出() override;
    std::uint64_t 读取进展序号() const override;
    bool 请求停止已成立() override;
    std::optional<新隔离调用证据> 读取已关闭调用证据() const override;
    std::optional<新状态信息> 读取本地状态(稳定编码) const override;
    std::optional<新状态信息> 读取最新特征状态(稳定编码,稳定编码,稳定编码) const override;
    新二次特征计算结果 比较接收数量状态(const 新状态信息&,const 新状态信息&) const override;
    std::optional<新状态信息> 读取固定消息状态(稳定编码,稳定编码) const override;
    std::optional<新动态信息> 读取本地动作(稳定编码) const override;
    std::optional<新动态信息> 读取本地变化(稳定编码) const override;
    std::optional<新外设消息信息> 按提交读取发送消息(std::uint64_t) const override;
    bool 提交已完整写出(std::uint64_t) const override;
    std::optional<新外设消息信息> 读取消息(稳定编码 n) const override { return 读取模拟消息(n); }
    std::vector<新外设消息信息> 读取消息组(稳定编码 n) const override { return 读取模拟消息组(n); }
    新场景事实构成读取结果 读取连接构成() const override;
    新交互写入读回 写入本次连接交互者(const 方法参数场景&,const 新隔离连接完成材料&) override;
    新方法词条参数读取结果 读取模拟词条挂接(稳定编码) const noexcept override;
    std::optional<std::vector<新模拟普通名称信息>> 读取模拟普通名称(稳定编码) const;
    std::optional<std::vector<稳定编码>> 读取模拟全部名称概念(稳定编码) const;
    新方法参数特征读取结果 读取模拟存在参数特征(std::uint32_t,稳定编码) const noexcept override;
    std::vector<新本能函数条件角色材料> 读取本次存在参数特征读取组() const;
    std::optional<新方法初始必要条件定义> 读取本次必要条件(const 方法参数场景&) const override;
    新交互求值状态 读取绑定环境(const 方法参数场景&,新交互绑定&) override;
    新存在概念匹配状态 核验绑定存在概念(稳定编码,稳定编码) override;
    std::optional<新特征信息> 读取交互者(稳定编码) override;
    新交互求值状态 读取场景事实(const 新方法初始场景事实限定&,const std::vector<新方法参数角色绑定>&) const override;
    新交互求值状态 读取本次结果场景事实(const 新方法本次场景事实引用&,
        const std::vector<新方法参数角色绑定>&, 稳定编码, 稳定编码,
        新交互连接过程& 输出) const override;
    稳定编码 建立本次动作(const 方法参数场景&,const 新交互绑定&) override;
    新交互写入读回 写入交互者(const 新交互绑定&,稳定编码) override;
    bool 已请求停止() const noexcept override;
    std::vector<新方法初始场景事实限定> 读取本次场景事实组() const;
    void 释放有序样例();
    // false表示已有查询仍在途或真实闭包外引用仍在；不清除样例和退出责任。
    bool 尝试释放有序样例();
    void 停止样例后继发布() noexcept;
    std::optional<稳定编码> 读取模拟存在来源(稳定编码 本地存在) const;
    std::optional<稳定编码> 读取模拟任务来源(稳定编码 本地任务) const;
    std::optional<新任务虚拟存在引用> 查找任务虚拟存在引用(稳定编码) const noexcept override;
    std::optional<新任务虚拟存在特征组> 读取任务虚拟存在特征组(const 新任务虚拟存在引用&) const noexcept override;
    void 开始记录复制上下文读取(const std::function<bool()>& 停止检查 = {});
    bool 结束记录复制上下文读取();
    // 归类提交后、关闭调用前读取完整F及历史；只产生观察轨迹。
    std::optional<新特征信息> 观察本次归类结果() const;
    // 只返回已关闭调用窗口中最后由方法实际提交的F身份；结果值仍须正式读回。
    std::vector<稳定编码> 读取本次写回特征组() const;
    std::optional<新任务虚拟存在特征组> 读取模拟集合任务治理(std::uint32_t, 稳定编码) const noexcept override;
    std::vector<新模拟任务成员读取> 读取任务成员记录() const;
    std::optional<std::vector<稳定编码>> 读取模拟存在特征组(稳定编码) const noexcept override;
    std::optional<稳定编码> 读取模拟所属场景(稳定编码) const noexcept override;
    稳定编码 建立模拟动作() override;
    新模拟操作状态 模拟递增计数(稳定编码,稳定编码) override;
    新模拟操作状态 推进模拟输入() override;
    新模拟操作状态 模拟集合加入成员(稳定编码,稳定编码,稳定编码) override;

    std::optional<std::vector<新方法参数角色绑定>> 读取参数绑定() const noexcept;
    // 读取第位置个有序输入（1起，含N之后私有追加输入）的本地节点；样例未建立时为空。
    std::optional<稳定编码> 读取有序输入节点(std::uint32_t 位置) const noexcept;
    // 不可变的真实执行材料。来源编码按值保存，不对现实节点取得引用。
    稳定编码 模拟根节点() const noexcept override;
    bool 核验模拟参数(稳定编码, const std::vector<新方法参数角色绑定>&) const noexcept override;
    std::optional<新特征信息> 读取模拟特征(稳定编码) const noexcept override;
    新模拟局部特征概念读取结果 读取模拟局部特征概念(稳定编码) const noexcept override;
    std::optional<新特征值信息> 读取模拟特征值材料(稳定编码) const noexcept override;
    std::optional<新任务虚拟存在读回> 读取任务虚拟存在引用(const 新任务虚拟存在引用&) const noexcept override;
private:
    friend class 抽象材料加工;
    class 抽象材料加工* 当次加工_ = nullptr;
    void 提交材料进展(const 方法参数场景&,稳定编码 动作,std::int64_t 进展);
    正式信息参数读取结果 读取本地归类材料(稳定编码,稳定编码) const;
    正式信息参数读取结果 读取本地语言范围参数(稳定编码,稳定编码) const;
    struct 本地归类特征概念 final {
        稳定编码 节点,类型根,父概念,值域节点;
        std::vector<稳定编码> 值域材料;
        std::optional<稳定编码> 覆盖正式概念;
    };
    std::optional<本地归类特征概念> 读取本地归类特征概念(稳定编码) const;
    std::optional<本地归类特征概念> 查找本地归类概念覆盖(稳定编码) const;
    std::optional<std::vector<稳定编码>> 读取归类混合子概念(稳定编码) const;
    std::optional<新特征匹配定义快照> 读取本地特征实际定义(稳定编码) const;
    struct 本地归类名称准备 final {
        bool 已取得=false;
        bool 新建名称=false;
        std::optional<基础组内字段内容> 名称引用;
        std::vector<std::uint64_t> 目标概念组;
    };
    本地归类名称准备 准备本地归类名称(稳定编码,稳定编码,稳定编码,基础节点组追加请求&) const;
    struct 本地归类历史准备 final {
        std::int64_t 新命中次数=0;
        bool 标准值改变=false;
        std::vector<稳定编码> 删除的本地字段;
    };
    本地归类历史准备 准备本地归类历史更新(稳定编码,
        const 基础组内字段内容&,基础节点组追加请求&,const 基础节点结构&,
        const std::vector<基础联合节点读取项>&) const;
    struct 本地归类候选 final {
        基础节点组追加请求 请求;
        本地归类名称准备 名称;
        std::optional<基础组内字段内容> 目标材料;
        std::vector<稳定编码> 删除的本地字段;
        bool 值改变=false;
        // 仅表示概念分支已组装，仍需L1前提及发表后接管。
        bool 概念分支已准备=false;
        std::optional<std::size_t> 后状态槽,变化槽;
        std::optional<稳定编码> 前状态;
        std::optional<std::int64_t> 新步骤;
        新本能词条归类回执 待填回执;
    };
    // 调用方持样例锁并负责在候选返回后持续持锁至发表；正式owner读取时本函数暂时释放锁。
    // 单C及名称、历史、状态共同发表，成功后由同一调用接管。
    std::optional<本地归类候选> 准备本地归类候选(稳定编码,稳定编码,稳定编码,稳定编码,稳定编码,
        std::unique_lock<std::recursive_mutex>&,bool& 已观察停止) const;
    bool 处理隔离停止(bool 已观察停止);
    static 新本能词条归类回执 填回本地归类回执(本地归类候选&&,const 基础节点组追加结果&);
    const 新本能词条归类回执& 接管本地归类结果(稳定编码,本地归类候选&&,基础节点组追加结果&&,
        std::unique_lock<std::recursive_mutex>&);
    新词条归类动作结果 准备本地归类动作(const 方法参数场景&);
    新词条归类提交结果 读取本地归类结果(const 方法参数场景&) const;
    新词条归类提交结果 提交本地归类候选(const 方法参数场景&);
    struct 词典接收提供者;
    struct 词典接收准备;
    void 建立本地词典接收场景();
    新词典接收准备结果 准备本地词典接收(稳定编码,const std::vector<稳定编码>&) noexcept;
    新词典接收提交结果 提交本地词典接收(词典接收准备&,新消息待发表凭据&&,新状态结果引用参与接口&) noexcept;
    新词典接收提交结果 续接本地词典接收(稳定编码,新词典处理阶段参与接口&) noexcept;
    新词典结果参与准备结果 准备调用词典结果内部(稳定编码,const 新词典执行结果来源*,
        std::optional<稳定编码>,std::optional<稳定编码>) noexcept;
    bool 复制词典材料初值(const std::vector<新模拟有序参数输入>&,
        const std::vector<新模拟词典材料复制输入>&,const std::vector<std::size_t>&,
        const std::vector<稳定编码>&,稳定编码);
    稳定编码 建立本地参数动作(const 方法参数场景&,
        const 新隔离阶段动作请求&,std::uint32_t 主体位置,std::optional<稳定编码> 语言输入 = {});
    新本能函数本次条件结果对 运行本地分界采用(const 方法参数场景&,bool 准入);
    std::optional<新隔离分界回执> 读取本地分界回执(稳定编码 调用) const;
    新本能需求材料读回 读取本地需求材料(const 方法参数场景&) const;
    新本能已发布需求核验结果 核验本地需求结果(
        const 方法参数场景&,稳定编码,const 新本能已发布需求结果&,bool 要求关闭) const;
    void 发布模拟数值变化(稳定编码 特征,std::int64_t 新值,bool 环境输入);
    新交互求值状态 读取隔离连接过程(稳定编码 调用,稳定编码 主动作,
        const 新交互绑定&,const 新消息连接输入构成&,新交互连接过程&) const;
    void 发布模拟消息(const 新方法模拟消息输入定义&,const std::string&,std::int64_t 触发时间);
    新隔离提交结果 发布本地消息(稳定编码 F,稳定编码 W,稳定编码 对端,
        新外设消息方向,const std::string&,std::int64_t,std::optional<std::uint64_t>,
        std::optional<稳定编码> 动作, bool 方法写入,
        const std::function<void(基础节点组追加请求&,稳定编码,std::size_t,std::size_t,std::uint64_t)>& 附加 = {});
    新交互写入读回 发布本地队列(稳定编码 F,const std::vector<std::uint64_t>&,
        std::optional<稳定编码> 动作,bool 方法写入,
        const std::function<void(基础节点组追加请求&,std::size_t,std::size_t)>& 附加 = {});
    std::optional<新特征信息> 读取模拟特征内部(稳定编码,bool 正式定位,
        std::optional<新特征匹配定义快照>* 实际定义=nullptr,
        const 新特征匹配定义快照* 已取得定义=nullptr,
        const 基础节点结构* 特征快照=nullptr,
        const std::vector<基础联合节点读取项>* 命中快照组=nullptr) const noexcept;
    struct 实现;
    std::unique_ptr<实现> 实现_;
};
} // namespace 海中鱼巣
