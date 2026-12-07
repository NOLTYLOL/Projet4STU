#pragma once
#include <array>
#include <cstddef>

inline constexpr int largeurFenetre = 800;
inline constexpr int hauteurFenetre = 600;

struct Rectangle {
    float x, y, w, h;
};

struct Jeu {
    Rectangle joueur{368, 168, 65, 30};
    std::size_t prochaine = 0;
};

void recommencer(Jeu& jeu);
void avancer(Jeu& jeu, float dx, float dy, float secondes);
bool victoire(const Jeu& jeu);