#pragma once
#include "日志系统.h"
#include <chrono>
#include <sstream>
#include <array>
#include <thread>

namespace 海中鱼巣 {
// 仅用于观测。锁内仅写定长记录，交接锁外输出，所有时间均与工作回执同一稳态时钟。
class 治理分段计时 final {
    struct 段 { const wchar_t* 名; std::int64_t 末,锁,读; std::uint64_t 号; };
    static inline thread_local 治理分段计时* 当前{};
    治理分段计时* 前=当前;
    const wchar_t* 类;
    std::uint64_t 工作;
    std::array<段,384> 组;
    size_t 数{};
    std::int64_t 起=时(),锁{},读{};
    bool 满{};
#ifdef HY_EGO_DEBUG_LOG_TASK_TIMELINE
    struct 锁段 { std::int64_t 等,得,放; };
    std::array<锁段,64> 任务锁组;
    size_t 锁数{},省略{};
#endif
public:
#ifdef HY_EGO_DEBUG_LOG_TASK_TIMELINE
    // 只在最外层释放时记一次，持锁处不格式化、不写文件。无观测上下文的调用不推断归属。
    static void 任务锁(std::int64_t 等,std::int64_t 得) noexcept {
        if(!当前)return;
        const auto 放=时();
        if(放-等<1000)return;
        if(当前->锁数==当前->任务锁组.size()){++当前->省略;return;}
        当前->任务锁组[当前->锁数++]={等,得,放};
    }
#endif
    static std::int64_t 时() noexcept {
        return std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
    }
    explicit 治理分段计时(const wchar_t* 类别,std::uint64_t 号=0) noexcept : 类(类别),工作(号){
        if constexpr (调试切片信息<调试切片::TASK_TIMELINE>::开启) 当前=this;
    }
    治理分段计时(const 治理分段计时&)=delete;
    ~治理分段计时(){ 当前=前; }
    static void 记(const wchar_t* 名,std::uint64_t 号=0) noexcept {
        if(auto* p=当前){
            if(p->数==p->组.size()){p->满=true;return;}
            p->组[p->数++]={名,时(),p->锁,p->读,号};
            p->锁=p->读=0;
        }
    }
    struct 联合读取 {
        std::int64_t 开=当前 ? 时() : 0,得{};
        void 获锁() noexcept { if(开) 得=时(); }
        ~联合读取(){if(当前 && 得){当前->锁+=得-开;当前->读+=时()-得;}}
    };
    void 输出() noexcept {
#ifdef HY_EGO_DEBUG_LOG_TASK_TIMELINE
        if(锁数) {
            try {
                std::wostringstream 文;
                文<<L"任务互斥 W="<<工作<<L" 线程="<<std::this_thread::get_id()<<L" 省略="<<省略;
                for(size_t i=0;i<锁数;++i){
                    const auto& v=任务锁组[i];
                    文<<L" "<<v.等<<L"/"<<v.得<<L"/"<<v.放;
                }
                (void)记录运行日志(L"任务分段",类,文.str());
            } catch(...) {}
            锁数=省略=0;
        }
#endif
        if(!数)return;
        if(组[数-1].末-起>=10000 || 满 || 工作) try {
            std::wostringstream s;
            s<<L"W="<<工作<<L" 起点="<<起<<L" 截断="<<满<<L" 线程="<<std::this_thread::get_id()<<L" 各段微秒=阶段@标识+累计/联合等锁/联合读取";
            for(size_t i=0;i<数;++i){
                const auto& v=组[i];
                s<<L' '<<v.名<<L'@'<<v.号<<L'+'<<v.末-起<<L'/'<<v.锁<<L'/'<<v.读;
            }
            (void)记录运行日志(L"任务分段",类,s.str());
        } catch(...) {}
        起=组[数-1].末;数=0;满=false;
    }
};
}