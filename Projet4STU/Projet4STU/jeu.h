#pragma once
#include "Background.h"
#include "niveau.h"
#include "Background.h"
#include <array>
#include <vector>
#include <cstddef>

inline constexpr int largeurFenetre = 800;
inline constexpr int hauteurFenetre = 600;
inline constexpr int nbFramesJoueur = 7;

struct Rectangle {
    float x, y, w, h;
};

enum class TypeEnnemi {
    Basique = 0,
    Rapide = 1,
    Tank = 2
};

struct Ennemi {
    Rectangle hitbox;
    int hp = 0;
    float tempsHit = 0.0f;
    TypeEnnemi type = TypeEnnemi::Basique;
    float vitesseX = 150.0f;
    int points = 100;
    float movement = 0.0f;
    float cooldownTir = 1.0f;
};

struct Projectile {
    Rectangle hitbox;
    float vitesseX = 600.0f;
    int damage = 1;
    float vitesseY = 0.0f;
};

struct Jeu {
    int numeroNiveau = 1;
    Rectangle joueur{ 368, 168, 65, 30 };
    float inclinaisonJoueur = 3.0f;
    bool propulseurActif = false;
    float tempsFlamme = 0.0f;
    std::vector<Projectile> projectiles;
    std::vector<Projectile> projectilesEnnemis;
    float cooldownTir = 0.0f;
    std::vector<Ennemi> ennemis;
    std::size_t prochaine = 0;
    int score = 0;
    int vies = 3;
    float tempsInvincible = 0.0f;
    float distance = 0.0f;
    bool dansMenu = true;
    bool dansOptions = false;
    bool enPause = false;
    int choixMenu = 0;
    int choixPause = 0;
    float tempsMenu = 0.0f;
    float tempsTransition = 0.0f;
    Niveau niveau;
};

void recommencer(Jeu& jeu);
void chargerNiveau(Jeu& jeu, Background& background, int numero = 1, bool nouvellePartie = true);
void avancer(Jeu& jeu, float dx, float dy, float secondes);
bool niveauTermine(const Jeu& jeu);
bool victoire(const Jeu& jeu);
bool defaite(const Jeu& jeu);
void tirer(Jeu& jeu);
void ennemishooter(Jeu& jeu, float secondes);
bool seRecouvrent(const Rectangle& ennemis, const Rectangle& projectile);