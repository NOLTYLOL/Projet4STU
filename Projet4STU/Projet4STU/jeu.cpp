#include "jeu.h"
#include <algorithm>
#include <cmath>

void recommencer(Jeu& jeu)
{
    jeu = Jeu{};
}

bool victoire(const Jeu& jeu)
{
    return jeu.prochaine == jeu.balises.size();
}

void avancer(Jeu& jeu, float dx, float dy, float secondes)
{
    constexpr float vitesse = 240.0f;
    Rectangle& joueur = jeu.joueur;
    const float longueur = std::sqrt(dx * dx + dy * dy);
    if (longueur > 0.0f) {
        joueur.x += dx / longueur * vitesse * secondes;
        joueur.y += dy / longueur * vitesse * secondes;
    }

    joueur.x = std::clamp(joueur.x, 0.0f, largeurFenetre - joueur.w);
    joueur.y = std::clamp(joueur.y, 0.0f, hauteurFenetre - joueur.h);
}