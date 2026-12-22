#pragma once
#include "../widgets/draw.hpp"
#include "pose.hpp"

namespace studio {
struct Figure {
    void draw(Surface &ui, float x, float y, float angle, bool graphite, bool silhouette, float bones, C bc) {
        if (!ui.effect.project || !ui.effect.rig)
            return;

        constexpr float scale = 402.f / 188.f;
        constexpr float hw = pose::halfWidth * scale, hh = pose::halfHeight * scale;
        const float cy = y + 201;
        const float lift = silhouette ? 0.f : .65f * std::sin(ui.time * 2.35f);
        const auto tex = ui.effect.project(ui.effect.mesh, angle, silhouette ? 2 : int(graphite), lift);
        if (tex)
            ui.dl->AddImage(tex, {x - hw, cy - hh}, {x + hw, cy + hh}, {0, 0}, {1, 1}, ui.al(white));

        if (bones <= 0)
            return;
        // Project the same posed anchors and chest displacement used by the mesh pass.
        auto anchor = [&](int i) -> V {
            const auto p = ui.effect.rig->joints[i];
            return {x + pose::projectedX(p, angle) * scale,
                    cy + (p.y - pose::centerY - lift * pose::chestWeight(p.y)) * scale};
        };
        auto bone = [&](int a, int b) {
            const auto u = anchor(a), v = anchor(b);
            ui.line(u.x, u.y, v.x, v.y, fade(bc, bones), 2.1f);
        };
        for (int k = 0; k < 5; k++)
            bone(k, k + 1);
        for (int k : {6, 9, 12, 15}) {
            bone(k < 12 ? 1 : 5, k);
            bone(k, k + 1);
            bone(k + 1, k + 2);
        }
        bone(12, 15);
    }
};
} // namespace studio
