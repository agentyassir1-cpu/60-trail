#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

// Geometría pura: no toca el juego. P es cualquier tipo con .x y .y
//
// Devuelve cuánto hay que mover cada punto (solo para dibujarlo) para que
// ningún diente del zigzag mida menos de minSize. El último punto del camino
// (la punta del wave) nunca se mueve.
template <class P>
std::vector<P> toothOffsets(std::vector<P> const& path, float minSize) {
    std::vector<P> offsets(path.size(), P{0.f, 0.f});

    for (size_t i = 1; i + 1 < path.size(); i++) {
        float ax = path[i].x - path[i - 1].x, ay = path[i].y - path[i - 1].y;
        float bx = path[i + 1].x - path[i].x, by = path[i + 1].y - path[i].y;
        float al = std::hypot(ax, ay), bl = std::hypot(bx, by);
        if (al < 0.001f || bl < 0.001f) continue;

        // dirección hacia "afuera" de la esquina
        float ox = ax / al - bx / bl, oy = ay / al - by / bl;
        float ol = std::hypot(ox, oy);
        if (ol < 0.5f) continue; // casi recto: no es un diente
        ox /= ol;
        oy /= ol;

        float size = std::fabs(ax * ox + ay * oy);
        // el tramo que llega a la punta todavía está creciendo: no se mide
        if (i + 2 < path.size()) {
            size = std::min(size, std::fabs(bx * ox + by * oy));
        }

        if (size < minSize) {
            float push = (minSize - size) * 0.5f;
            offsets[i] = P{ox * push, oy * push};
        }
    }
    return offsets;
}
