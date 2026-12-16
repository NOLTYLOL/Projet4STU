#include "Background.h"
#include "jeu.h"
#include "affichage.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <algorithm>
#include <string>
#include <iostream>

std::string trouverCheminNiveau(int numero)
{
    const std::string nom = "level/Level" + std::to_string(numero) + ".txt";
    std::ifstream testLocal(nom);
    if (testLocal) {
        return nom;
    }
    const char* base = SDL_GetBasePath();
    if (base) {
        const std::string cheminBase = std::string(base) + nom;
        std::ifstream testBase(cheminBase);
        if (testBase) {
            return cheminBase;
        }
    }
    return "";
}

void chargerNiveauCourant(Jeu& jeu, Background& background, int numero = 1, bool nouvellePartie = true)
{
    const int scoreSauvegarde = jeu.score;
    const int viesSauvegarde = jeu.vies;
    const Rectangle joueurSauvegarde = jeu.joueur;

    jeu = Jeu{};
    jeu.numeroNiveau = numero;

    if (!nouvellePartie) {
        jeu.score = scoreSauvegarde;
        jeu.vies = viesSauvegarde;
        jeu.joueur = joueurSauvegarde;
        jeu.dansMenu = false;
        jeu.tempsTransition = 2.0f;
    }

    std::string chemin = trouverCheminNiveau(numero);
    if (chemin.empty()) {
        chemin = "level/Level" + std::to_string(numero) + ".txt";
    }
    chargerNiveau(chemin, jeu.niveau);
    jeu.aNiveauSuivant = !trouverCheminNiveau(numero + 1).empty();
    background.vitesse = jeu.niveau.vitesseDefilement;
    background.departTour = false;
    background.decalageTourX = 0.0f;
}

SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom)
{
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return nullptr;
    }
    const std::string chemin = std::string(base) + "assets/" + nom;
    SDL_Texture* image = IMG_LoadTexture(rendu, chemin.c_str());
    if (!image) SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
    return image;
}

int main(int, char**)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Parinvaders", largeurFenetre,
        hauteurFenetre, 0, &fenetre, &rendu)) {
        SDL_Log("Fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Texture* imageProjectile = chargerImage(rendu, "projectiles.png");
    if (!imageProjectile) {
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }
    SDL_SetTextureScaleMode(imageProjectile, SDL_SCALEMODE_NEAREST);

    Background background;
    if (!chargerBackground(rendu, background)) {
        SDL_DestroyTexture(imageProjectile);
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }
    SDL_Texture* imageJoueur = chargerImage(rendu, "joueur.png");
    if (!imageJoueur) {
        SDL_DestroyTexture(imageProjectile);
        detruireBackground(background);
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }
    SDL_Texture* imageFlamme = chargerImage(rendu, "flamme.png");
    if (!imageFlamme) {
        SDL_DestroyTexture(imageJoueur);
        SDL_DestroyTexture(imageProjectile);
        detruireBackground(background);
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }
    SDL_SetTextureScaleMode(imageFlamme, SDL_SCALEMODE_NEAREST);

    SDL_Texture* imageEnnemis = chargerImage(rendu, "ennemis.png");
    if (!imageEnnemis) {
        SDL_DestroyTexture(imageFlamme);
        SDL_DestroyTexture(imageJoueur);
        SDL_DestroyTexture(imageProjectile);
        detruireBackground(background);
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* imageEnnemisHit = chargerImage(rendu, "ennemisHit.png");
    if (!imageEnnemisHit) {
        SDL_DestroyTexture(imageEnnemis);
        SDL_DestroyTexture(imageFlamme);
        SDL_DestroyTexture(imageJoueur);
        SDL_DestroyTexture(imageProjectile);
        detruireBackground(background);
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* imageVictoire = chargerImage(rendu, "victoire.png");
    if (!imageVictoire) {
        SDL_DestroyTexture(imageEnnemisHit);
        SDL_DestroyTexture(imageEnnemis);
        SDL_DestroyTexture(imageFlamme);
        SDL_DestroyTexture(imageJoueur);
        SDL_DestroyTexture(imageProjectile);
        detruireBackground(background);
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* imageDefaite = chargerImage(rendu, "defaite.png");
    if (!imageDefaite) {
        SDL_DestroyTexture(imageVictoire);
        SDL_DestroyTexture(imageEnnemisHit);
        SDL_DestroyTexture(imageEnnemis);
        SDL_DestroyTexture(imageFlamme);
        SDL_DestroyTexture(imageJoueur);
        SDL_DestroyTexture(imageProjectile);
        detruireBackground(background);
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* imageBoss = chargerImage(rendu, "boss.png");

    Jeu jeu;
    chargerNiveau(jeu, background);
    Uint64 precedent = SDL_GetTicksNS();
    bool enCours = true;
    int codeSortie = 0;
    while (enCours) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) {
                enCours = false;
            }
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) {
                const SDL_Scancode touche = e.key.scancode;
                if (jeu.dansMenu) {
                    if (jeu.dansOptions) {
                        if (touche == SDL_SCANCODE_ESCAPE || touche == SDL_SCANCODE_RETURN || touche == SDL_SCANCODE_SPACE) {
                            jeu.dansOptions = false;
                            jeu.tempsMenu = 0.0f;
                        }
                    }
                    else {
                        if (touche == SDL_SCANCODE_ESCAPE) {
                            enCours = false;
                        }
                        else if (touche == SDL_SCANCODE_W || touche == SDL_SCANCODE_UP) {
                            jeu.choixMenu = (jeu.choixMenu + 2) % 3;
                            jeu.tempsMenu = 0.0f;
                        }
                        else if (touche == SDL_SCANCODE_S || touche == SDL_SCANCODE_DOWN) {
                            jeu.choixMenu = (jeu.choixMenu + 1) % 3;
                            jeu.tempsMenu = 0.0f;
                        }
                        else if (touche == SDL_SCANCODE_RETURN || touche == SDL_SCANCODE_SPACE) {
                            if (jeu.choixMenu == 0) {
                                chargerNiveau(jeu, background);
                                jeu.dansMenu = false;
                            }
                            else if (jeu.choixMenu == 1) {
                                jeu.dansOptions = true;
                                jeu.tempsMenu = 0.0f;
                            }
                            else if (jeu.choixMenu == 2) {
                                enCours = false;
                            }
                        }
                    }
                }
                else if (jeu.enPause) {
                    if (touche == SDL_SCANCODE_ESCAPE) {
                        jeu.enPause = false;
                    }
                    else if (touche == SDL_SCANCODE_W || touche == SDL_SCANCODE_UP) {
                        jeu.choixPause = (jeu.choixPause + 2) % 3;
                        jeu.tempsMenu = 0.0f;
                    }
                    else if (touche == SDL_SCANCODE_S || touche == SDL_SCANCODE_DOWN) {
                        jeu.choixPause = (jeu.choixPause + 1) % 3;
                        jeu.tempsMenu = 0.0f;
                    }
                    else if (touche == SDL_SCANCODE_RETURN || touche == SDL_SCANCODE_SPACE) {
                        if (jeu.choixPause == 0) {
                            jeu.enPause = false;
                        }
                        else if (jeu.choixPause == 1) {
                            chargerNiveau(jeu, background);
                            jeu.dansMenu = false;
                        }
                        else if (jeu.choixPause == 2) {
                            jeu.enPause = false;
                            jeu.dansMenu = true;
                            jeu.choixMenu = 0;
                            jeu.tempsMenu = 0.0f;
                        }
                    }
                }
                else {
                    if (touche == SDL_SCANCODE_ESCAPE) {
                        if (victoire(jeu) || defaite(jeu)) {
                            jeu.dansMenu = true;
                            jeu.dansOptions = false;
                            jeu.choixMenu = 0;
                            jeu.tempsMenu = 0.0f;
                        }
                        else {
                            jeu.enPause = true;
                            jeu.choixPause = 0;
                            jeu.tempsMenu = 0.0f;
                        }
                    }
                    else if (touche == SDL_SCANCODE_R) {
                        if (victoire(jeu) || defaite(jeu)) {
                            chargerNiveauCourant(jeu, background, 1, true);
                        }
                        else {
                            chargerNiveauCourant(jeu, background, jeu.numeroNiveau, false);
                            jeu.tempsTransition = 0.0f;
                        }

                        chargerNiveauCourant(jeu, background);
                        jeu.dansMenu = false;
                    }
                }
            }
        }
        
        if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        const float dx = static_cast<float>(touches[SDL_SCANCODE_D]) - static_cast<float>(touches[SDL_SCANCODE_A]);
        const float dy = static_cast<float>(touches[SDL_SCANCODE_S]) - static_cast<float>(touches[SDL_SCANCODE_W]);
        if (!jeu.dansMenu && !jeu.enPause && touches[SDL_SCANCODE_SPACE]) {
            tirer(jeu);
        }

        avancer(jeu, dx, dy, dt);
        if (jeu.departTour) {
            background.departTour = true;
        }
        if (background.departTour && background.decalageTourX >= largeurFenetre * 2.0f
            && !jeu.boss.actif && !jeu.boss.vaincu) {
            jeu.boss.actif = true;
        }
        if (jeu.aNiveauSuivant && niveauTermine(jeu)) {
            chargerNiveauCourant(jeu, background, jeu.numeroNiveau + 1, false);
        }
        if (!jeu.dansMenu && !jeu.enPause && !victoire(jeu) && !defaite(jeu)) {
            avancerBackground(background, dt);
        }

        if (!dessiner(rendu, jeu, background, imageJoueur, imageEnnemis, imageFlamme, imageProjectile, imageEnnemisHit, imageVictoire, imageDefaite, imageBoss)) {
            SDL_Log("Dessin : %s", SDL_GetError());
            codeSortie = 1;
            break;
        }
        SDL_Delay(16);
    }

    if (imageBoss) SDL_DestroyTexture(imageBoss);
    if (imageFlamme) SDL_DestroyTexture(imageFlamme);
    SDL_DestroyTexture(imageProjectile);
    SDL_DestroyTexture(imageJoueur);
    SDL_DestroyTexture(imageDefaite);
    SDL_DestroyTexture(imageVictoire);
    SDL_DestroyTexture(imageEnnemisHit);
    SDL_DestroyTexture(imageEnnemis);
    detruireBackground(background);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return codeSortie;
}
