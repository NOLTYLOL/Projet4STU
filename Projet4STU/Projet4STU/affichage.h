#pragma once
#include "Background.h"
#include "jeu.h"
#include <SDL3/SDL_render.h>

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu, const Background& background,
    SDL_Texture* imageJoueur, SDL_Texture* imageEnnemis, SDL_Texture* imageFlamme = nullptr,
    SDL_Texture* imageProjectile = nullptr, SDL_Texture* imageEnnemisHit = nullptr,
    SDL_Texture* imageVictoire = nullptr, SDL_Texture* imageDefaite = nullptr,
    SDL_Texture* imageBoss = nullptr);