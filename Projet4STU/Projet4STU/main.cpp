#include "Sdl.h"
#include "affichage.h"
#include "jeu.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>

int main(int, char**)
{
    AppSDL app;
    if (!initialiserSDL(app)) {
        return 1;
    }

    Jeu jeu;
    chargerNiveau(jeu, app.background);
    Uint64 precedent = SDL_GetTicksNS();
    bool enCours = true;
    int codeSortie = 0;

    while (enCours) {
        gererEvenements(jeu, app.background, enCours);
        if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        const float dx = static_cast<float>(touches[SDL_SCANCODE_D]) - static_cast<float>(touches[SDL_SCANCODE_A]);
        const float dy = static_cast<float>(touches[SDL_SCANCODE_S]) - static_cast<float>(touches[SDL_SCANCODE_W]);
        if (!jeu.dansMenu && !jeu.enPause && touches[SDL_SCANCODE_SPACE]) {
            if (tirer(jeu)) {
                jouerSonTir(app);
            }
        }

        avancer(jeu, dx, dy, dt);
        if (jeu.tirEnnemi) {
            jouerSonTirEnnemi(app);
        }
        if (jeu.joueurHit) {
            jouerSonJoueurHit(app);
        }
        if (jeu.departTour) {
            app.background.departTour = true;
        }
        if (app.background.departTour && app.background.decalageTourX >= largeurFenetre * 2.0f
            && !jeu.boss.actif && !jeu.boss.vaincu) {
            jeu.boss.actif = true;
        }
        if (jeu.aNiveauSuivant && niveauTermine(jeu)) {
            chargerNiveau(jeu, app.background, jeu.numeroNiveau + 1, false);
        }
        if (!jeu.dansMenu && !jeu.enPause && !victoire(jeu) && !defaite(jeu)) {
            avancerBackground(app.background, dt);
        }

        if (!dessiner(app.rendu, jeu, app.background, app.imageJoueur, app.imageEnnemis, app.imageFlamme,
            app.imageProjectile, app.imageEnnemisHit, app.imageVictoire, app.imageDefaite, app.imageBoss)) {
            SDL_Log("Dessin : %s", SDL_GetError());
            codeSortie = 1;
            break;
        }
        SDL_Delay(16);
    }

    quitterSDL(app);
    return codeSortie;
}
