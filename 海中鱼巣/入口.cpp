// 文件规则：入口只接收参数、调用启动解析与唯一顶层程序并映射退出码。
#include "启动选项.数据.h"
#include "程序运行结果.数据.h"
#include "启动.程序入口.h"
#include "启动.应用程序.h"

#ifdef HY_EGO_DEBUG_LOG_FUNCTION_TIMING
#include "核心/日志系统.h"
#endif
int main(int 参数数量, char* 参数组[]) {
#ifdef HY_EGO_DEBUG_LOG_FUNCTION_TIMING
    海中鱼巣::日志系统内部::函数计时::汇报(L"main");
#endif
    const auto 解析 = 海中鱼巣::解析并验证启动选项(参数数量, 参数组);
    if (!解析.成功()) {
        return 海中鱼巣::映射进程退出码(解析, nullptr);
    }
    const auto 运行 = 海中鱼巣::运行海中鱼巣(解析.选项);
#ifdef HY_EGO_DEBUG_LOG_FUNCTION_TIMING
    海中鱼巣::日志系统内部::函数计时::汇报(L"运行返回");
#endif
    return 海中鱼巣::映射进程退出码(解析, &运行);
}
