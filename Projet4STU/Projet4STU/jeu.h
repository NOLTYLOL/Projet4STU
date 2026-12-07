#pragma once
#include <array>
#include <cstddef>

inline constexpr int largeurFenetre = 800;
inline constexpr int hauteurFenetre = 600;

struct Rectangle {
    float x, y, w, h;
};

struct Jeu {
    Rectangle joueur{368, 168, 64, 64};
    std::array<Rectangle, 3> balises{{
        {80, 80, 32, 32}, {680, 440, 32, 32}, {400, 120, 32, 32}
    }};
    std::size_t prochaine = 0;
};

void recommencer(Jeu& jeu);
void avancer(Jeu& jeu, float dx, float dy, float secondes);
bool victoire(const Jeu& jeu);