#include "结构.语言.h"

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
using namespace 条文内部;
namespace {
constexpr std::int64_t 归属 = 9210;
constexpr std::array<const char*, 7> 标记{类型标记,
    "HY-Ego/4240/自然语言组织根/v1", "HY-Ego/4240/语言节点类型/v1",
    "HY-Ego/4240/语言登记键字段/v1", "HY-Ego/4240/语言出处字段/v1",
    "HY-Ego/4240/语言创建UTC纳秒字段/v1", "HY-Ego/4240/自然语言组织根类型/v1"};
constexpr std::array<std::size_t, 7> 类型位{0,6,0,0,0,0,0};
bool 已批准(std::string_view 键) { return 键 == "zh-CN" || 键 == "en"; }
}

答 重构_语言类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = false;
    首建_ = 方式 == 重构_引导方式::受控首建;
    return 受理<答>([&](答& 回) {
        if (&库_ != &材料_.库_) { 回.状态 = 判::输入非法; return; }
        if (!材料_.就绪_) { 回.状态 = 判::未初始化; return; }
        if (!初始化键(库_, 方式, 标记, 键_, 回, 类型位)) return;
        if (材料_.键_[0] != 键_[0]) { 失败(回, 判::前提变化); return; }
        就绪_ = true;
    });
}

重构_语言结果 重构_语言类::登记(std::string_view 名, bool 建立) const noexcept {
    return 受理<重构_语言结果>([&](重构_语言结果& 回) {
        if (!就绪_ || !材料_.就绪_) { 回.状态 = 判::未初始化; return; }
        if (!已批准(名)) { 回.状态 = 判::输入非法; return; }
        const auto& 根 = 键_[1];
        const std::string 键(名);
        回.步骤 = 步::定位;
        读取请求 求;
        读取项 范围{邻接项{根, 方向::出向, 边类::父子, 归属}};
        范围.同宿主.push_back({键_[3], 字段内容{直接值{键}}});
        求.项.push_back(范围);
        求.项.push_back(读取项{宿主字段项{根, 键_[0]}});
        for (auto 文 : 标记) 求.项.push_back(标记项(文));
        auto 核根 = [&](const 读取结果& 读) {
            if (!核引用(读.逐项[1], 根, 键_[0], 键_[6], 回)) return false;
            for (std::size_t i = 0; i < 标记.size(); ++i)
                if (!正确标记(读.逐项[2+i], 标记[i], 键_[i], 回)) return false;
            return true;
        };
        读取结果 读;
        if (!取(库_, 求, 读, 回) || !核根(读)) return;
        bool 新 = 读.逐项.front().empty();
        if (新 && !建立) { 回.状态 = 判::未找到; return; }
        if (新 && !首建_) { 回.状态 = 判::材料缺失; return; }
        重构_条文 据{};
        据.用途 = 重构_条款::语言登记;
        变化组 组;
        if (!材料_.收取({&据,1}, 回, 新 ? &组 : nullptr)) {
            if (回.状态 == 判::未找到) 回.状态 = 判::材料缺失;
            return;
        }
        外部关系 边{};
        if (新) {
            组.前提.emplace_back(集合要求{范围, std::vector<记录>{}, true});
            for (std::size_t i = 1; i < 求.项.size(); ++i)
                组.前提.emplace_back(集合要求{求.项[i], std::vector<记录>{*读.逐项[i].front().全项}, true});
            const auto 时 = 创建时间();
            if (时 <= 0) { 回.状态 = 判::内部不一致; return; }
            const 本片位置 本{0};
            组.项.push_back(变化项{新节点{端点{根}, 归属}});
            组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[2]}}});
            组.项.push_back(变化项{新字段{本, 键_[3], 直接值{键}}});
            组.项.push_back(变化项{新字段{本, 键_[4], 端点{据.身份.编码}}});
            组.项.push_back(变化项{新字段{本, 键_[5], 直接值{时}}});
            const auto 数 = 组.项.size();
            回.步骤 = 步::发布;
            if (!核发表(库_.发布({std::move(组)}), 数, 回)) return;
            const auto& 映 = 回.发表->映射.front();
            if (!映.父边) { 失败(回, 判::内部不一致); return; }
            边 = {*映.父边, 根, 映.编码, 边类::父子, 归属};
        } else {
            auto* 已有 = 取边(读.逐项[0], 回);
            if (!已有) return;
            边 = *已有;
        }
        auto 独读 = [&] {
            const auto& 点 = 边.目标;
            const auto 起 = 求.项.size();
            求.项.push_back(读取项{邻接项{点, 方向::入向, 边类::父子}});
            for (std::size_t i : std::array<std::size_t,4>{0,3,4,5})
                求.项.push_back(读取项{宿主字段项{点, 键_[i]}});
            if (!取(库_, 求, 读, 回) || !核根(读)) return false;
            const auto& 项 = 读.逐项;
            auto* 出 = 取边(项[0], 回);
            if (!出) return false;
            auto* 入 = 取边(项[起], 回);
            if (!入) return false;
            if (边.源 != 根 || 边.角色 != 归属 || 边 != *入 || 边 != *出) {
                回.状态 = 判::前提变化;
                return false;
            }
            if (!核引用(项[起+1], 点, 键_[0], 键_[2], 回)
                || !核引用(项[起+3], 点, 键_[4], 据.身份.编码, 回)) return false;
            auto* 文 = 取值(项[起+2], 点, 键_[3], 回);
            if (!文) return false;
            auto* 直 = 取值(项[起+4], 点, 键_[5], 回);
            if (!直) return false;
            auto* 时 = std::get_if<std::int64_t>(直);
            if (!时 || *时 <= 0 || *文 != 直接值{键}) { 回.状态 = 判::损坏; return false; }
            回.信息 = 重构_语言信息{{点}, 边.编码, 根, 键, 据.身份, *时};
            return true;
        };
        回.步骤 = 步::独读;
        if (!独读()) {
            if (回.状态 != 判::已发表读回失败) 失败(回, 回.状态);
            return;
        }
        回.状态 = 新 ? 判::新建 : 建立 ? 判::复用 : 判::已读;
        回.步骤 = 步::交付;
    });
}

重构_语言结果 重构_语言类::建立或取得语言(std::string_view 键) noexcept { return 登记(键, true); }
重构_语言结果 重构_语言类::按登记键查询(std::string_view 键) const noexcept { return 登记(键, false); }

重构_语言结果 重构_语言类::获取语言(重构_语言身份 身份) const noexcept {
    return 受理<重构_语言结果>([&](重构_语言结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        if (身份.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
        回.步骤 = 步::定位;
        读取请求 求;
        求.项 = {读取项{按码项{种类::节点, 身份.编码}}, 读取项{宿主字段项{身份.编码, 键_[3]}}};
        读取结果 读;
        if (!取(库_, 求, 读, 回)) return;
        if (读.逐项[0].empty()) { 回.状态 = 判::未找到; return; }
        if (读.逐项[1].empty()) { 回.状态 = 判::非本类; return; }
        auto* 直 = 取值(读.逐项[1], 身份.编码, 键_[3], 回);
        if (!直) return;
        auto* 键 = std::get_if<std::string>(直);
        if (!键 || !已批准(*键)) { 回.状态 = 判::损坏; return; }
        回 = 按登记键查询(*键);
        if (回.状态 == 判::未找到 || (回.信息 && 回.信息->身份.编码 != 身份.编码)) {
            回.状态 = 判::损坏;
            回.信息.reset();
        }
    });
}
} // namespace 海中鱼巣
