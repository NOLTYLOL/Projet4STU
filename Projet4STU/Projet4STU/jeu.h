#pragma once
#include <array>
#include <vector>
#include <cstddef>

inline constexpr int largeurFenetre = 800;
inline constexpr int hauteurFenetre = 600;
inline constexpr int nbFramesJoueur = 7;

struct Rectangle {
    float x, y, w, h;
};

struct hp {
	int ennemis = 1;
	int  joueur = 3;
};


struct Projectile {
    Rectangle hitbox;
    float vitesseX = 600.0f;
	int damage = 1;
};

struct Jeu {
    Rectangle joueur{ 368, 168, 65, 30 };
    float inclinaisonJoueur = 3.0f;
    bool propulseurActif = false;
    float tempsFlamme = 0.0f;
    std::vector<Projectile> projectiles;
    float cooldownTir = 0.0f;
    Rectangle ennemis[1]{
        {500, 250, 64, 64}
    };
    std::size_t prochaine = 0;
};

void recommencer(Jeu& jeu);
void avancer(Jeu& jeu, float dx, float dy, float secondes);
bool victoire(const Jeu& jeu);
void tirer(Jeu& jeu);
bool seRecouvrent(const Rectangle& ennemis, const Rectangle& projectile);
bool death(const Jeu& jeu, const hp& vie, const Projectile& projectile);
