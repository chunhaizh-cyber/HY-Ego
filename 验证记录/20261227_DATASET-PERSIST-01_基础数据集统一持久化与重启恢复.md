# DATASET-PERSIST-01 统一持久化与重启恢复施工记录

## 1. S0 与交付边界

2026-12-27，用户要求开始实现。原设计发布基线 `b5e6fd9f6`，原计划激活提交 `115f636e0`，精确索引提交 `4327158a63db89ca8c0ebe8f029108465a01d3d1`。计划 v0.2 对应 blob `48decc458917cd1ead4e06b40972eb2d5d6d557e`。依据 [原计划](../计划/20261227_DATASET-PERSIST-01_基础数据集统一持久化与重启恢复实施计划_v0.1.md)、[详细设计](../规范/详细设计/20261227_DATASET-PERSIST-01_基础数据集统一持久化与重启恢复详细设计_v0.1.md)、4015 §15、4080 §§6–8、8120、8121、R175。

核对主工作区、Git、计划索引、函数用途及真实读写点。main 与远端一致，原暂存区为空。忽略无关的 `.workbuddy/` 和旧工作树，不借用其文件。现有基础数据集有三张主表、六组内存索引、单调发号、封存片段和结构自键。旧初始化材料及临时内存自检都不承担跨进程恢复。普通装配仍有匿名键、进程根、未决学习记录号和结算位置等缺口，须在 S3–S5 完成。当前只做离线施工，实际库、正常进程、端口及用户备份均未操作。

## 2. S1 与 S2 实现及静态核对

这两段共用一次提交边界，合并交付。仅在显式打开后生效。普通应用尚未接入。首建前宿主须生成并保全非零 128 位标识，重开须核同。首次启动完成前可以分组建立引导材料。已核收库重开时先禁写，当前进程核验完成后再通过同一核收入口解除停写。首建、重开及失败停门分别处理。失败的打开不能回退内存，已使用的实例也不能被换库。

| 写入族 | 取材、发布与回读边界 |
| --- | --- |
| 单节点、带上级节点、关系与字段建立 | 先预留发号，再以私有新增表和索引组装。提交后合入，失败消耗的号码不复用 |
| 删除节点、删除关系、删除字段、整组删除 | 原引用保护在先。记录原编码及前像摘要，删除后恢复须核引用闭包 |
| 关系和字段修改 | 准备后像与新索引。核同身份，按实际差异收集，提交后交付 |
| 原子建立、追加、互引及比较变化 | 记录实际新号区间和受影响旧号。追加内的原位整数、当前赋值、饱和递增、组内引用及混合删除共用一帧 |
| 封存及组合 | 封存不写。组合解析后沿一次原子追加发布，实例封存身份不跨进程 |
| 自键 | 保留新节点自键同组写入。既有节点补自键在原独占锁内核异主重名，已有整组复用逐码独读 |
| 检查点与恢复 | 头、快照、日志和每帧核身份、界、摘要与前驱。只读已确认前缀，尾部留原文件，下次写前换段。恢复候选先核三表跨表唯一、编码预留界、引用与六组索引，再交付。检查点另读新文件与原数据逐项核同后切换 |
| 故障 | 结构化写口可报资源失败或停写拒绝。提交未定、确认后交付异常及旧返回类型无法表示的持久故障进入工程处理。正常关闭在使用者全部停下后由宿主显式调用，不以析构代替 |

实现使用固定本地 NTFS 卷、逐目录路径核对、独占文件租约、分块写入、刷新和同目录替换后回读。技术读写没有领域知识。文件上限和检查点间隔可由宿主指定，默认分别为 512 MiB 和 32 MiB。旧段和候选不自动删除。未证明存储设备在掉电时仍能保持先前提交，普通启动接线前仍须核实平台条件、容量和实际恢复。

## 3. 验证证据

本机原始目录 `D:/TEMP/海中鱼巣-codex/dataset-persist-20261227`。每轮 `build-N.env` 记录工作区、HEAD 与输入 SHA-256，`.out` 和 `.log` 为控制台及 MSBuild 原日志，`.exit` 为退出码和 EXE、PDB 的 SHA-256。工程为根目录 `海中鱼巣.slnx`，VS 18 Community 的 amd64 MSBuild，`/t:Build /m /p:Platform=x64 /p:PreferredToolArchitecture=x64`，CL 为 `/MP6`，LINK 为 `/CGTHREADS:2`。下列均为提交前本轮工作区构建，未混入其他维护内容，未作为纯提交重建。

| 轮次 | 配置及差异 | 结果 |
| --- | --- | --- |
| 1 | Release x64，首版 | 退出 0，0 警告 0 错误。后续补了尾部、重名、停写和交付故障处理 |
| 2 | Debug x64，含上述修订 | 退出 0，0 警告 0 错误。之后进一步区分恢复停写时的结构化入口拒绝 |
| 3 | Release x64，S1–S2 发布候选 | 退出 0，0 警告 0 错误，8 份输入 SHA-256 与工作区逐项复核相符 |

第 3 轮产物 SHA-256 如下。

```text
exit=0 2026-12-27T16:06:26.1120215+08:00
8CEA5F816C4A3E3147884DD0CA48522AE73DBA960B4D222C93AD8FE13DEB17FD D:\海中鱼巣\x64\Release\海中鱼巣.exe
CE06FF668AA0F4F11453A0ABA041FAF8D776188BD760B52AE3D483440D4FD8BB D:\海中鱼巣\x64\Release\海中鱼巣.pdb
```

4080 公开面静态核查只确认原 CRUD 无公开签名替换，新增宿主四操作和必要技术类型。未取得统一公开面检查器和统一黑盒驱动运行证据。未使用测试夹具或另建试验工程。

| 验收 | 状态与下一步 |
| --- | --- |
| P01、P02、P03 | 未运行。待 S6 后从全新独占隔离目录首建，按原身份对照两次重开、发号、增删改及全部组写 |
| P04、P05 | 未运行。待正常来话或教材学习形成新知识，重开补种前核同读回，另句使用及方法查找 |
| P06、P07 | 未运行。学习队列、教材进度和未决结果的原所有者尚须落入正式结构，须证明不中断交付、不重发 |
| P08、P09 | 未运行。未证明缺损、混库、占用、未确认尾部、断电、容量及关闭异常。保全原件，严禁操作实际库 |
| P10 | 未运行。待完整启动恢复前置具备后再验教材、来话及资源开销 |

## 4. 代码知识变更清单

S1–S2 结果提交待填。模块为 `海中鱼巣/核心/基础数据集`，原 h、cpp 与新增的持久格式、持久存储各一对内部文件。原工程及筛选器同步登记。稳定函数身份以本节文件、所属类和完整签名共同定位。新增宿主四入口与内部存储、读写编解码、交付守卫的用途卡待建。原 CRUD、自键及封存的写入时序、锁内核验和故障边界用途卡待更新，旧知识覆盖状态待复核。调试切片无。没有删除公开入口，退出持久提交以前直接改内存的相应写入次序及单独按当前节点判定自键复用的做法。

直接调用变化见第 2 节。原读口在取锁后核可用性，原写口持相同独占锁核当前请求并生成结构写集，经持久会话预留、写入、发布头，然后原入口交付内存结果。读回用现有插入及索引维护函数，存储层不调用领域。没有新增线程、历史读口或导入通道。函数清单如下。

**底座原文件的细粒度写入、批写及自键。分配、发布、加锁组建和追加并核自键为私有，其余入口沿用原可见性。**

```cpp
稳定编码 基础数据集::分配编码()
基础结构操作状态 发表基础结构自键( 基础数据集& 数据, std::span<const 基础自键定义> 定义组)
基础结构操作状态 基础数据集::原子删除节点结构( const std::vector<稳定编码>& 节点组, const std::vector<稳定编码>& 字段关系组, const std::vector<稳定编码>& 外部关系组) noexcept
void 基础数据集::发布新增已加锁(基础数据集& 新增)
稳定编码 基础数据集::新建节点() noexcept
稳定编码 基础数据集::新建节点(稳定编码 上级节点) noexcept
bool 基础数据集::删除节点(稳定编码 节点) noexcept
基础节点建立结果 基础数据集::原子建立节点( const 基础节点建立请求& 请求) noexcept
基础节点组建立结果 基础数据集::原子建立节点组( const std::vector<基础组内新节点>& 请求) noexcept
基础节点组建立结果 基础数据集::原子建立节点组已加锁( const std::vector<基础组内新节点>& 请求, std::optional<稳定编码> 上级节点)
基础节点组追加结果 基础数据集::原子追加节点组( const 基础节点组追加请求& 请求) noexcept
基础节点组追加结果 基础数据集::追加并核自键( const 基础节点组追加请求& 请求, std::span<const 基础自键定义> 新自键) noexcept
基础字段组合变化结果 基础数据集::原子比较变更字段组( const 基础字段组合变化请求& 请求) noexcept
基础互引节点建立结果 基础数据集::原子建立互引节点( const 基础互引节点建立请求& 请求) noexcept
基础互引节点操作状态 基础数据集::原子删除互引节点( const 基础互引节点删除请求& 请求) noexcept
稳定编码 基础数据集::添加关系(稳定编码 源节点, 稳定编码 目标节点, 基础外部关系类型 类型, std::int64_t 角色或顺序) noexcept
bool 基础数据集::修改关系(稳定编码 关系, 稳定编码 源节点, 稳定编码 目标节点, 基础外部关系类型 类型, std::int64_t 角色或顺序) noexcept
基础结构操作状态 基础数据集::修改关系受检(稳定编码 关系, 稳定编码 源节点, 稳定编码 目标节点, 基础外部关系类型 类型, std::int64_t 角色或顺序) noexcept
bool 基础数据集::删除关系(稳定编码 关系) noexcept
稳定编码 基础数据集::添加字段值( 稳定编码 节点, 稳定编码 字段节点, 基础值 值) noexcept
稳定编码 基础数据集::添加字段节点( 稳定编码 节点, 稳定编码 字段节点, 稳定编码 目标节点) noexcept
bool 基础数据集::修改字段值(稳定编码 字段关系, 基础值 值) noexcept
bool 基础数据集::修改字段节点( 稳定编码 字段关系, 稳定编码 目标节点) noexcept
bool 基础数据集::删除字段(稳定编码 字段关系) noexcept
```

**只读与封存。保留原公开签名，在原共享锁或封存锁中核对生命周期。**

```cpp
基础节点组追加状态 基础数据集::核验联合节点预期( const std::vector<基础联合节点快照>& 预期) const noexcept
基础结构自键读回 读取基础结构自键( const 基础数据集& 数据, std::span<const std::string_view> 标记组)
bool 基础数据集::有入向字段引用(稳定编码 节点, 稳定编码 忽略所属节点) const noexcept
基础结构操作状态 基础数据集::检查节点结构引用闭包( const std::vector<稳定编码>& 节点组, const std::vector<稳定编码>& 自有字段关系组, const std::vector<稳定编码>& 结构外部关系组, const std::vector<稳定编码>& 允许外部入向字段关系组) const noexcept
std::optional<基础节点> 基础数据集::查询节点(稳定编码 节点) const noexcept
基础节点组追加状态 基础数据集::核验只读预期(const 基础只读预期& 预期) const noexcept
基础片段封存结果 基础数据集::封存原子追加片段( const 基础节点组追加请求& 请求) noexcept
基础片段组合结果 基础数据集::原子追加封存片段组( const std::vector<基础封存追加片段>& 片段组) noexcept
基础节点结构结果 基础数据集::查询完整节点结构(稳定编码 节点) const noexcept
基础引用节点结构结果 基础数据集::查询字段引用节点结构( 稳定编码 目标节点, 稳定编码 字段节点) const noexcept
基础结构操作状态 基础数据集::查询节点组自有结构(const std::vector<稳定编码>& 节点组, std::vector<std::pair<稳定编码, std::optional<基础节点结构>>>& 结果) const noexcept
基础联合节点查询结果 基础数据集::查询节点组完整结构( const std::vector<稳定编码>& 节点组) const noexcept
std::optional<基础外部关系> 基础数据集::查询关系(稳定编码 关系) const noexcept
std::vector<基础外部关系> 基础数据集::查询源关系( 稳定编码 源节点, 基础外部关系类型 类型) const
std::vector<基础外部关系> 基础数据集::查询目标关系( 稳定编码 目标节点, 基础外部关系类型 类型) const
std::optional<基础字段关系> 基础数据集::查询字段关系( 稳定编码 字段关系) const noexcept
std::vector<基础字段关系> 基础数据集::查询字段( 稳定编码 节点, 稳定编码 字段节点) const
std::vector<基础字段关系> 基础数据集::查询目标字段( 稳定编码 目标节点, 稳定编码 字段节点) const
```

**基础数据集.持久格式.cpp 中新增的宿主公开入口。**

```cpp
数据集打开结果 基础数据集::打开(const 数据集打开请求& 请求) noexcept
数据集存储结果 基础数据集::核收首次引导() noexcept
数据集存储结果 基础数据集::形成检查点() noexcept
数据集存储结果 基础数据集::关闭() noexcept
```

**基础数据集内部新增交付和恢复操作。结构写集的模板定义在同名内部头文件。**

```cpp
void 基础数据集::准备恢复索引()
void 基础数据集::安装恢复候选已加锁(基础数据集& 候选) noexcept
void 基础数据集::核验可用已加锁() const noexcept
基础数据集::写入守卫::~写入守卫() noexcept
void 基础数据集::预留编码已加锁(std::uint64_t 必需界)
void 基础数据集::提交写集已加锁(const 结构写集& 写集,std::uint64_t 下一编码)
void 基础数据集::结构写集::收集(const 基础节点* 前,const 基础节点* 后)
void 基础数据集::结构写集::收集(const 基础外部关系* 前,const 基础外部关系* 后)
void 基础数据集::结构写集::收集(const 基础字段关系* 前,const 基础字段关系* 后)
template<class 记录> void 新增(const 记录& 后)
template<class 记录> void 删除(const 记录& 前)
template<class 记录> void 替换(const 记录& 前, const 记录& 后)
template<class 表类型> void 收集新号(const 表类型& 表, std::uint64_t 起点)
```

**基础数据集私有持久会话的成员。**

```cpp
void 核验可写() const
explicit 持久会话(const 数据集打开请求& 请求)
void 切换(const 存储头& 新头,bool 首建 = false)
void 预留(std::uint64_t 界)
template<class 表> static void 加入(基础数据集& 集,表& 目标,typename 表::mapped_type 行)
template<class 表> static void 解表(基础数据集& 集,读端& 读,表& 目标,std::size_t 最小行宽)
template<class 表> static void 应用一项(基础数据集& 集,读端& 读,表& 目标,变更 操作, 稳定编码 编码,std::uint64_t 下界,std::uint64_t 上界)
static void 核闭包(const 基础数据集& 集,std::uint64_t 码)
void 回放(基础数据集& 集,读端 读,std::uint64_t& 预留界) const
void 读快照(基础数据集& 集,const 存储头& 来源,std::uint64_t& 预留界)
void 恢复(基础数据集& 集,数据集存储结果& 结果)
void 检查点(const 基础数据集& 集,bool 首建 = false)
void 写入(const 基础数据集& 集,const 结构写集& 写集,std::uint64_t 下一)
```

**持久格式文件内部的写端、读端、存储头和辅助函数，依源码分组。**

```cpp
// 约束和写端
void 要求(bool 条件, 存储状态 状态 = 存储状态::资料损坏)
void 单字(std::uint8_t 值)
void 原文(字节段 段)
void 无符号(std::uint64_t 值, unsigned 宽 = 8)
void 整数(std::int64_t 值)
void 编码(稳定编码 码)
void 写(const 基础节点& 节点)
void 写(const 基础外部关系& 边)
void 写(const 基础字段关系& 字段)
// 读端
std::size_t 余量() const
void 读完() const
字节段 取(std::uint64_t 长)
std::uint8_t 单字()
std::uint64_t 无符号(unsigned 宽 = 8)
std::int64_t 整数()
std::size_t 数量(std::size_t 最小宽)
template<class 定长> 定长 定长项()
稳定编码 编码()
基础节点 读(基础节点*)
基础外部关系 读(基础外部关系*)
基础字段关系 读(基础字段关系*)
// 文件与帧
template<class 项> 摘要值 记录摘要(const 项& 值)
template<class 项> void 写变更(字节组& 字节,表种 表,const 项* 前,const 项* 后)
字节组 封装(载体 类别,const 文件标识& 库,const 文件标识& 文件,字节段 内容)
读端 解包(读端& 源,载体 类别,const 文件标识& 库,const 文件标识& 文件)
// 存储头
字节组 编成() const
void 解析(字节段 字节)
数据集存储结果 捕获失败(数据集存储结果 结果,bool 未定) noexcept
```

**基础数据集.持久存储.cpp 的文件局部函数、摘要与文件句柄、内部目录租约。**

```cpp
[[noreturn]] void 失败(const char* 操作, DWORD 错误 = GetLastError())
void 核验状态(NTSTATUS 状态, const char* 操作)
~摘要句柄()
explicit 文件句柄(HANDLE 值) : 值_(值)
~文件句柄()
文件句柄(文件句柄&& 其他) noexcept
HANDLE 取() const noexcept
void 关闭()
std::wstring 十六进制(const 文件标识& 标识)
bool 合法数据名(std::wstring_view 名, bool 只许增量 = false)
std::wstring 实际路径(HANDLE 句柄)
void 核验对象(HANDLE 句柄, const std::wstring& 路径, bool 是目录)
文件句柄 打开文件(const std::wstring& 路径, DWORD 访问, DWORD 方式)
文件句柄 打开目录(const std::wstring& 路径)
std::wstring 固定卷根(std::wstring& 路径)
void 核空目录(const std::wstring& 目录, bool 已持租约)
std::uint64_t 文件长度(HANDLE 文件)
DWORD 分块(std::size_t 剩余) noexcept
void 写入并核收(文件句柄& 文件, std::uint64_t 起点, std::span<const std::uint8_t> 内容)
摘要值 摘要(std::span<const std::uint8_t> 内容)
文件标识 新标识()
std::wstring 文件名(bool 快照, const 文件标识& 标识)
目录租约::目录租约(const std::wstring& 绝对路径, bool 首建)
目录租约::~目录租约() = default
const std::wstring& 目录租约::目录() const
字节组 目录租约::读取(const std::wstring& 名, std::uint64_t 最大字节, bool* 有尾部)
std::uint64_t 目录租约::长度(const std::wstring& 名)
void 目录租约::新建(const std::wstring& 名, std::span<const std::uint8_t> 内容)
void 目录租约::追加(const std::wstring& 名, std::uint64_t 预期长度, std::span<const std::uint8_t> 内容)
void 目录租约::发布头(std::span<const std::uint8_t> 内容, bool 首建, bool& 可能已切换)
void 目录租约::关闭()
```
