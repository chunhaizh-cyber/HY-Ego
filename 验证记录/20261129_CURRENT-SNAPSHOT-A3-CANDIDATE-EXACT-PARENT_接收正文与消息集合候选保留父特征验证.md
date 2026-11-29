# 接收正文与消息集合候选保留父特征验证

实施计划 CURRENT-SNAPSHOT-A3-CANDIDATE-EXACT-PARENT v0.1，blob `92319cc651a7f6e90bf5da0350ffede6b81b4bca`。开工基线 `050f65732908940ab607654849b6f005091ac8d8`。主工作区 `D:/海中鱼巣`，分支 `main`。

## 实际变更

归组准备从现有正式概念定义读取比较和聚合规则。正文使用完整材料精确比较，消息集合使用消息集合身份判等，两者均按完整材料精确集合聚合。已确认无历史子组时，真实父历史无论有几个不同值，均返回保留父实例。有效历史子组仍返回用途待裁决，损坏结构沿原错误通道处理。现有当前值、标准值、历史命中、归组子关系校验及 I64 数量算法继续使用原流程。

## 编译与证据

```powershell
MSBuild.exe .\海中鱼巣.vcxproj /t:Build /p:Configuration=Release /p:Platform=x64 /p:PreferredToolArchitecture=x64 /m /nologo /v:minimal '/flp:logfile=日志/CURRENT-SNAPSHOT-A3-CANDIDATE-EXACT-PARENT/build.log;verbosity=normal'
```

使用正式工程默认目录，编译、链接退出 0，0 错误、0 警告，用时 00:00:39.00。285 项构建输入前后逐 blob 一致。Release 产物 SHA-256 为 `279DAE5C4EA471950CDD0F8D9E77B12714287A66676A5FF94E92838720BF3FF6`。工作区和暂存区差异检查通过。 [构建日志](../日志/CURRENT-SNAPSHOT-A3-CANDIDATE-EXACT-PARENT/build.log)

已编译，未运行测试。首收、历史多值、同源重放和已有合法子组未实测。集合状态与动态、持久发表、正式入站及服务需求承接不在本次施工范围。

## 代码知识变更清单

`新_特征类::准备候选接收特征归组` 的声明、调用方、返回结构和只读语义保持。现有概念读取同时提供比较与聚合规则。无旧子组的正文或集合候选按其正式规则返回保留父实例。无新增或退出函数，无调试切片或日志变更。对应函数用途卡待发布后更新。 [实际实现](../海中鱼巣/领域/新_特征类.cpp)
