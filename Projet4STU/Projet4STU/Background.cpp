#include "background.h"
#include "jeu.h"
#include <SDL3_image/SDL_image.h>
#include <cmath>
#include <string>

namespace {
    bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double cameraX)
    {
        double decalage = std::fmod(cameraX * plan.facteur, largeurFenetre);
        if (decalage < 0) decalage += largeurFenetre;

        SDL_FRect destination{
            static_cast<float>(-decalage),
            0.0f,
            static_cast<float>(largeurFenetre),
            static_cast<float>(hauteurFenetre)
        };

        if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
        destination.x += largeurFenetre;
        return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
    }
}

bool chargerBackground(SDL_Renderer* rendu, Background& background)
{
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return false;
    }

    for (auto& plan : background.plans) {
        const std::string chemin = std::string(base) + "assets/" + plan.fichier;
        plan.texture = IMG_LoadTexture(rendu, chemin.c_str());
        if (!plan.texture) {
            SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
            detruireBackground(background);
            return false;
        }
    }

    return true;
}

void avancerBackground(Background& background, float secondes)
{
    background.cameraX += background.vitesse * secondes;
}

bool dessinerBackground(SDL_Renderer* rendu, const Background& background)
{
    for (const auto& plan : background.plans) {
        if (!dessinerCalque(rendu, plan, background.cameraX)) return false;
    }
    return true;
}

void detruireBackground(Background& background)
{
    for (auto& plan : background.plans) {
        if (plan.texture) {
            SDL_DestroyTexture(plan.texture);
            plan.texture = nullptr;
        }
    }
}