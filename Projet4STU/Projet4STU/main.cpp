#include "Background.h"
#include "jeu.h"
#include "affichage.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>

int main(int, char**)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Paname Invaders", largeurFenetre,
        hauteurFenetre, 0, &fenetre, &rendu)) {
        SDL_Log("Fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }


    Background background;
    if (!chargerBackground(rendu, background)) {
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    Jeu jeu;
    Uint64 precedent = SDL_GetTicksNS();
    bool enCours = true;
    int codeSortie = 0;
    while (enCours) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT ||
                (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE)) {
                enCours = false;
            }
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
                e.key.scancode == SDL_SCANCODE_ESCAPE) {
				enCours = false;
            }
          
        }
        if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        const float dx = touches[SDL_SCANCODE_D] - touches[SDL_SCANCODE_A];
        const float dy = touches[SDL_SCANCODE_S] - touches[SDL_SCANCODE_W];

        avancer(jeu, dx, dy, dt);
        avancerBackground(background, dt);
        if (!dessiner(rendu, jeu, background)) {
            SDL_Log("Dessin : %s", SDL_GetError());
            codeSortie = 1;
            break;
        }
        SDL_Delay(16);
    }

    detruireBackground(background);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return codeSortie;
}

