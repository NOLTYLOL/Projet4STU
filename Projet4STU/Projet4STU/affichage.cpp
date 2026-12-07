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

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu, const Background& background)
{
    if (!SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255) ||
        !SDL_RenderClear(rendu)) {
        return false;
    }
    if (!dessinerBackground(rendu, background)) {
        return false;
    }
    return remplir(rendu, jeu.joueur, 255, 180, 65) && SDL_RenderPresent(rendu);
}