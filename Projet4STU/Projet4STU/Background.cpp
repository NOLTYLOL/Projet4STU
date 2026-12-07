//#include <SDL3/SDL.h>
//#include <SDL3/SDL_main.h>
//#include <SDL3_image/SDL_image.h>
//#include <array>
//#include <cmath>
//#include <string>
//
//constexpr int largeur = 800;
//constexpr int hauteur = 450;
//
//struct Calque {
//    const char* fichier;
//    double facteur;
//    SDL_Texture* texture = nullptr;
//};
//
//bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double cameraX) {
//    double decalage = std::fmod(cameraX * plan.facteur, largeur);
//    if (decalage < 0) decalage += largeur;
//    SDL_FRect destination{ static_cast<float>(-decalage), 0, largeur, hauteur };
//    if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
//    destination.x += largeur;
//    return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
//}
//
//int jouer(SDL_Renderer* rendu) {
//    std::array<Calque, 17> plans{ {
//    {"skycolor.png", 0.00},
//    {"moon.png", 0.02},
//    {"skycloud.png", 0.05},
//    {"backhill.png", 0.10},
//    {"backbuilding3.png", 0.15},
//    {"backbuilding2.png", 0.20},
//    {"backbuilding1.png", 0.25},
//    {"eifeltower.png", 0.1},
//    {"watercolor.png", 0.00},
//    {"reflectcloud.png", 0.05},
//    {"reflecteiffeltower.png", 0.1},
//    {"reflectbuilding.png", 0.45},
//    {"reflectriverbank.png", 0.50},
//    {"riversidebuilding.png", 0.45},
//    {"riverbankwithpeople.png", 0.50},
//    {"barge river.png", 0.70},
//    {"frontforest.png", 5.00}
//     } };
//    const char* base = SDL_GetBasePath();
//    if (!base) {
//        SDL_Log("Dossier du jeu : %s", SDL_GetError());
//        return 1;
//    }
//    for (auto& plan : plans) {
//        const std::string chemin = std::string(base) + "assets/" + plan.fichier;
//        plan.texture = IMG_LoadTexture(rendu, chemin.c_str());
//        if (!plan.texture) {
//            SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
//            return 1;
//        }
//    }
//
//    double cameraX = 0;
//    Uint64 precedent = SDL_GetTicksNS();
//    for (;;) {
//        SDL_Event e;
//        while (SDL_PollEvent(&e)) {
//            if (e.type == SDL_EVENT_QUIT ||
//                (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
//                return 0;
//        }
//        const Uint64 maintenant = SDL_GetTicksNS();
//        const double secondes = static_cast<double>(maintenant - precedent) / 1.0e9;
//        precedent = maintenant;
//        constexpr double vitesse = 200.0;
//        cameraX += vitesse * secondes;
//
//        if (!SDL_RenderClear(rendu)) break;
//        bool dessinOK = true;
//        for (const auto& plan : plans) {
//            if (!dessinerCalque(rendu, plan, cameraX)) {
//                dessinOK = false;
//                break;
//            }
//        }
//        if (!dessinOK || !SDL_RenderPresent(rendu)) break;
//        SDL_Delay(8);
//    }
//    SDL_Log("Dessin : %s", SDL_GetError());
//    return 1;
//}
//
//int main(int, char**) {
//    if (!SDL_Init(SDL_INIT_VIDEO)) {
//        SDL_Log("Initialisation : %s", SDL_GetError());
//        return 1;
//    }
//    SDL_Window* fenetre = nullptr;
//    SDL_Renderer* rendu = nullptr;
//    if (!SDL_CreateWindowAndRenderer("Parallaxe - fleches gauche / droite",
//        largeur, hauteur, 0, &fenetre, &rendu)) {
//        SDL_Log("Fenetre : %s", SDL_GetError());
//        SDL_Quit();
//        return 1;
//    }
//    const int resultat = jouer(rendu);
//    SDL_DestroyRenderer(rendu);
//    SDL_DestroyWindow(fenetre);
//    SDL_Quit();
//    return resultat;
//}