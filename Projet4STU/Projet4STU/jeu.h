#pragma once
#include <array>
#include <cstddef>

inline constexpr int largeurFenetre = 800;
inline constexpr int hauteurFenetre = 600;

struct Rectangle {
    float x, y, w, h;
};

struct Jeu {
    Rectangle joueur{100, 250, 65, 30};
   Rectangle ennemis[3]{ 
        {500, 250, 64, 64}, {680, 440, 64, 64}, {400, 120, 64, 64} };
		
    std::size_t prochaine = 0;
};

void recommencer(Jeu& jeu);
void avancer(Jeu& jeu, float dx, float dy, float secondes);
bool victoire(const Jeu& jeu);