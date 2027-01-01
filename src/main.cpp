#include <Geode/Geode.hpp>
#include <Geode/binding/PointNode.hpp>
#include <Geode/modify/HardStreak.hpp>

#include <chrono>
#include "teeth.hpp"

using namespace geode::prelude;

// Solo se modifica el DIBUJO del trail. No se tocan físicas, inputs,
// hitbox, FPS ni TPS.
class $modify(VisibleWaveTrail, HardStreak) {
    struct Fields {
        std::chrono::steady_clock::time_point nextDraw{};
    };

    void updateStroke(float dt) {
        auto mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) {
            return HardStreak::updateStroke(dt);
        }

        // Opcional: redibujar el trail solo 60 veces por segundo
        if (mod->getSettingValue<bool>("redraw-60")) {
            auto now = std::chrono::steady_clock::now();
            if (now < m_fields->nextDraw) return;
            auto step = std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                std::chrono::duration<double>(1.0 / 60.0)
            );
            m_fields->nextDraw = std::max(m_fields->nextDraw + step, now);
        }

        if (!m_pointArray || m_pointArray->count() < 2) {
            return HardStreak::updateStroke(dt);
        }

        float minSize = static_cast<float>(mod->getSettingValue<double>("tooth-size"));

        // 1. Copiar los puntos (juntando los repetidos)
        std::vector<CCPoint> path;
        std::vector<Ref<PointNode>> nodes;
        std::vector<CCPoint> originals;
        std::vector<size_t> where;

        auto push = [&path](CCPoint const& p) {
            if (path.empty() || path.back().getDistance(p) > 0.01f) {
                path.push_back(p);
            }
        };

        for (unsigned int i = 0; i < m_pointArray->count(); i++) {
            auto node = static_cast<PointNode*>(m_pointArray->objectAtIndex(i));
            push(node->m_point);
            nodes.push_back(node);
            originals.push_back(node->m_point);
            where.push_back(path.size() - 1);
        }
        push(m_currentPoint);

        // 2. Agrandar los dientes pequeños
        auto offsets = toothOffsets(path, minSize);
        for (size_t i = 0; i < nodes.size(); i++) {
            auto const& off = offsets[where[i]];
            nodes[i]->m_point = ccp(originals[i].x + off.x, originals[i].y + off.y);
        }

        // 3. Dibujar y dejar todo como estaba
        HardStreak::updateStroke(dt);

        for (size_t i = 0; i < nodes.size(); i++) {
            nodes[i]->m_point = originals[i];
        }
    }
};
