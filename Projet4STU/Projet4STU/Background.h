#pragma once
#include <SDL3/SDL.h>
#include <array>

struct Calque {
    const char* fichier;
    double facteur;
    SDL_Texture* texture = nullptr;
    bool estTour = false;
};

struct Background {
    std::array<Calque, 17> plans{ {
        {"skycolor.png", 0.00},
        {"moon.png", 0.00},
        {"skycloud.png", 0.05},
        {"backhill.png", 0.10},
        {"eifeltower.png", 0.05, nullptr, true},
        {"backbuilding3.png", 0.15},
        {"backbuilding2.png", 0.20},
        {"backbuilding1.png", 0.25},
        {"watercolor.png", 0.00},
        {"reflectcloud.png", 0.05},
        {"reflecteiffeltower.png", 0.1, nullptr, true},
        {"reflectbuilding.png", 0.45},
        {"reflectriverbank.png", 0.50},
        {"riversidebuilding.png", 0.45},
        {"riverbankwithpeople.png", 0.50},
        {"barge river.png", 0.70},
        {"frontforest.png", 3.00}
    } };
    double cameraX = 0.0;
    double cameraTourX = 0.0;
    double vitesse = 200.0;
    bool departTour = false;
    float decalageTourX = 0.0f;
};

bool chargerBackground(SDL_Renderer* rendu, Background& background);
void avancerBackground(Background& background, float secondes);
bool dessinerBackground(SDL_Renderer* rendu, const Background& background);
void detruireBackground(Background& background);
