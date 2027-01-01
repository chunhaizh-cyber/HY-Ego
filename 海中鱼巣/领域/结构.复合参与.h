#pragma once
#include "结构.场景.h"
#include "结构.不可变材料.h"
#include <algorithm>
#include "结构.概念.h"
#include <map>
#include <set>

namespace 海中鱼巣 {
// 只在本次调用内传递局部位置和一致性证据。
struct 重构_复合参与 {
    using 端=基础数据::端点;
    using 码=基础数据::稳定码;
    using 位=基础数据::本片位置;
    using 结=重构_结构结论;
    using 数=std::int64_t;
    新_基础数据集& 库;
    const 重构_加工服务& 服务;
    const std::array<码,16>& 动键;
    重构_复合结果& 回;
    bool 写;
    重构_特征值类* 保存;
    基础数据::变化组 组{};
    重构_复合投影 实{};
    std::array<码,16> 键{};
    端 动{},定义{},单位{};
    std::vector<端> 域;
    static constexpr 数 成员=0x44594E4D;
    bool 绑定() {
        using namespace 定键内部;
        constexpr std::array<const char*,16> 名{
            "HY-Ego/7170/状态出现时间间隔类型/v1",
            "HY-Ego/7170/左状态FT/v1",
            "HY-Ego/7170/右状态FT/v1",
            "HY-Ego/7170/算法/v1",
            "HY-Ego/1180/前状态/v1",
            "HY-Ego/1180/后状态/v1",
            "HY-Ego/1180/已饱和/v1",
            "HY-Ego/1180/实际阶次/v1",
            "HY-Ego/7191/变化位置类型/v1",
            "HY-Ego/7160/完整材料有限域成员/v1",
            "HY-Ego/7100/普通存在概念类型/v1",
            "HY-Ego/7100/自身特征投影/v1",
            "HY-Ego/7161/计量依据/v1",
            "HY-Ego/7191/成员序号/v1",
            "HY-Ego/7191/通道内次序/v1",
            "HY-Ego/4110/所属特征概念字段/v1"};
        答 引导;
        if (!初始化键(库,写 ? 重构_引导方式::受控首建 : 重构_引导方式::原库重开,名,键,引导)) {
            static_cast<答&>(回)=std::move(引导); return false;
        }
        return true;
    }
    bool 拒(结 因=结::损坏) { 回.状态=因; return false; }
    bool 读(基础数据::读取项 项,基础数据::读取结果& 见) {
        return 定键内部::取保护(库,基础数据::读取请求{{项}},见,组,回);
    }
    端 建(端 上,数 角色) {
        using namespace 基础数据;
        位 位置{组.项.size()};
        组.项.push_back(变化项{新节点{上,角色}});
        return 位置;
    }
    bool 子(端 上,数 角色,端& 本,bool 共享=false) {
        using namespace 基础数据;
        if (auto* 父=std::get_if<码>(&上)) {
            读取结果 见;
            if (!读(读取项{邻接项{*父,方向::出向,边类::父子,角色}},见)) return false;
            if (!见.逐项[0].empty()) {
                auto* 边=条文内部::取边(见.逐项[0],回);
                if (!边 || 边->源!=*父 || 边->角色!=角色) return 拒();
                本=边->目标;
                return 父核(边->目标,*父,角色);
            }
            if (!写 || !共享) return 拒(结::材料缺失);
            std::get<集合要求>(组.前提.back()).最终唯一=true;
        }
        本=建(上,角色);
        return true;
    }
    bool 父核(码 本,码 上,数 角色) {
        using namespace 基础数据;
        读取结果 见;
        if (!读(读取项{邻接项{本,方向::入向,边类::父子}},见)) return false;
        auto* 边=条文内部::取边(见.逐项[0],回);
        return 边 && ((边->源==上 && 边->目标==本 && 边->角色==角色) || 拒());
    }
    bool 字(端 点,码 名,基础数据::写入内容 值) {
        using namespace 基础数据;
        if (std::holds_alternative<位>(点)) {
            组.项.push_back(变化项{新字段{点,名,值}});
            return true;
        }
        auto 本=std::get<码>(点);
        读取结果 见;
        if (!读(读取项{宿主字段项{本,名}},见)) return false;
        if (auto* 引=std::get_if<端>(&值)) {
            auto* 目标=std::get_if<码>(引);
            if (!目标) return 拒();
            return 定键内部::核引用(见.逐项[0],本,名,*目标,回);
        }
        auto* 项=条文内部::取值(见.逐项[0],本,名,回);
        return 项 && (*项==std::get<直接值>(值) || 拒());
    }
    bool 引(端 点,码 名,端 值) { return 字(点,名,值); }
    bool 记(端 点,码 名,数 值) { return 字(点,名,基础数据::直接值{值}); }
    bool 取引(码 点,码 名,码& 出) {
        using namespace 基础数据;
        读取结果 见;
        if (!读(读取项{宿主字段项{点,名}},见)) return false;
        auto* 项=定键内部::单字段(见.逐项[0],点,名,回);
        if (!项) return false;
        auto* 值=std::get_if<码>(&项->内容);
        if (!值 || *值==码{}) return 拒();
        出=*值;
        return true;
    }
    bool 数量(端 点,std::size_t n,std::optional<数> 角色={}) {
        using namespace 基础数据;
        if (std::holds_alternative<位>(点)) return true;
        读取结果 见;
        if (!读(读取项{邻接项{std::get<码>(点),方向::出向,边类::父子,角色}},见)) return false;
        return 见.逐项[0].size()==n || 拒();
    }
};
} // namespace 海中鱼巣
