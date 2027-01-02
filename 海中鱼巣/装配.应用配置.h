#pragma once
#include <cstdint>
#include <string>

namespace 海中鱼巣 {

inline constexpr std::uint64_t 普通应用默认邮箱容量 = 256;
inline constexpr std::uint64_t 普通应用默认资源重试间隔毫秒 = 100;
inline constexpr std::uint64_t 普通应用默认线程进入等待毫秒 = 5000;
// 默认停止窗口覆盖正常在途筹办/采集的收束；仍以真实停止见证决定成功。
inline constexpr std::uint64_t 普通应用默认线程停止回收等待毫秒 = 120000;

struct 普通应用配置 final {
    static constexpr char 登录名词面[] = "登录名";
    static constexpr char 姓名词面[] = "姓名";
    static constexpr char 权限角色词面[] = "权限角色";
    static constexpr char 名字词面[] = "名字";
    static constexpr char 性别词面[] = "性别";
    static constexpr char 第一权限人角色原文[] = "第一权限人";
    static constexpr char 第一权限人存在键[] = "HY-Ego/8121/权限人/第一权限人存在节点/v1";
    std::uint64_t 自我线程邮箱容量 = 普通应用默认邮箱容量;
    std::uint64_t 任务管理线程邮箱容量 = 普通应用默认邮箱容量;
    std::uint64_t 资源重试间隔毫秒 = 普通应用默认资源重试间隔毫秒;
    std::uint64_t 线程进入等待毫秒 = 普通应用默认线程进入等待毫秒;
    std::uint64_t 线程停止回收等待毫秒 =
        普通应用默认线程停止回收等待毫秒;
    // 双根权重来自具名运行配置；普通应用默认让两根等权。
    std::int64_t 安全根初始权重 = 1;
    std::int64_t 服务根初始权重 = 1;
    std::string 第一权限人登录名 = "zch2005";
    std::string 第一权限人姓名 = "周春海";
    // 仅可信本机启动者设置；空字符串保留匿名文本会话。
    std::string 本次网页会话服务对象登录名;
    std::int64_t 学习初始权重 = 1;

    bool 重开已核收库 = false;
    friend bool operator==(const 普通应用配置&, const 普通应用配置&) = default;
};
} // namespace 海中鱼巣
