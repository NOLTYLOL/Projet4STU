#pragma once
#include "Background.h"
#include "jeu.h"
#include <SDL3/SDL.h>
#include <array>

struct Son {
    std::array<SDL_AudioStream*, 8> flux{};
    int index = 0;
    Uint8* data = nullptr;
    Uint32 taille = 0;
};

struct AppSDL {
    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    Background background;
    SDL_Texture* imageProjectile = nullptr;
    SDL_Texture* imageJoueur = nullptr;
    SDL_Texture* imageFlamme = nullptr;
    SDL_Texture* imageEnnemis = nullptr;
    SDL_Texture* imageEnnemisHit = nullptr;
    SDL_Texture* imageVictoire = nullptr;
    SDL_Texture* imageDefaite = nullptr;
    SDL_Texture* imageBoss = nullptr;
    SDL_AudioDeviceID audioDevice = 0;
    Son sonTir;
    Son sonTirEnnemi;
    Son sonJoueurHit;
};

bool initialiserSDL(AppSDL& app);
void quitterSDL(AppSDL& app);
void jouerSonTir(AppSDL& app);
void jouerSonTirEnnemi(AppSDL& app);
void jouerSonJoueurHit(AppSDL& app);
void gererEvenements(Jeu& jeu, Background& background, bool& enCours);
