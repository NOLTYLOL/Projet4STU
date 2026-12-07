#include "affichage.h"

namespace {
    bool remplir(SDL_Renderer* rendu, const Rectangle& r,
        Uint8 rouge, Uint8 vert, Uint8 bleu)
    {
        const SDL_FRect zone{ r.x, r.y, r.w, r.h };
        return SDL_SetRenderDrawColor(rendu, rouge, vert, bleu, 255)
            && SDL_RenderFillRect(rendu, &zone);
    }
}

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu, const Background& background, SDL_Texture* imageJoueur)
{
    if (!SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255) ||
        !SDL_RenderClear(rendu)) {
        return false;
    }
    if (!dessinerBackground(rendu, background)) {
        return false;
    }

    if (imageJoueur) {
        const SDL_FRect destination{ jeu.joueur.x, jeu.joueur.y, jeu.joueur.w, jeu.joueur.h };
        if (!SDL_RenderTexture(rendu, imageJoueur, nullptr, &destination)) {
            return false;
        }
    }
    else if (!remplir(rendu, jeu.joueur, 255, 180, 65)) {
        return false;
    }

    return SDL_RenderPresent(rendu);
}