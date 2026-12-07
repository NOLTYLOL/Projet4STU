#include "jeu.h"
#include <algorithm>
#include <cmath>

namespace {
    bool seRecouvrent(const Rectangle& a, const Rectangle& b)
    {
        return a.x < b.x + b.w && a.x + a.w > b.x &&
            a.y < b.y + b.h && a.y + a.h > b.y;
    }
}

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
    if (!victoire(jeu) && seRecouvrent(joueur, jeu.balises[jeu.prochaine])) {
        ++jeu.prochaine;
    }
}