#include "Sdl.h"
#include <SDL3_image/SDL_image.h>
#include <string>

namespace {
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

    void detruireTexture(SDL_Texture*& texture)
    {
        if (texture) {
            SDL_DestroyTexture(texture);
            texture = nullptr;
        }
    }

    void chargerSon(SDL_AudioDeviceID device, Son& son, const char* nom, float volume)
    {
        if (device == 0) return;
        const char* base = SDL_GetBasePath();
        if (!base) return;

        const std::string chemin = std::string(base) + "assets/" + nom;
        SDL_AudioSpec spec{};
        if (!SDL_LoadWAV(chemin.c_str(), &spec, &son.data, &son.taille)) {
            SDL_Log("Chargement audio %s : %s", chemin.c_str(), SDL_GetError());
            return;
        }

        for (SDL_AudioStream*& flux : son.flux) {
            flux = SDL_CreateAudioStream(&spec, nullptr);
            if (flux) {
                SDL_SetAudioStreamGain(flux, volume);
                SDL_BindAudioStream(device, flux);
            }
        }
    }

    void jouerSon(Son& son)
    {
        if (!son.data || son.taille == 0) return;

        SDL_AudioStream* flux = son.flux[son.index];
        son.index = (son.index + 1) % static_cast<int>(son.flux.size());
        if (!flux) return;

        SDL_ClearAudioStream(flux);
        SDL_PutAudioStreamData(flux, son.data, static_cast<int>(son.taille));
    }

    void detruireSon(Son& son)
    {
        for (SDL_AudioStream*& flux : son.flux) {
            if (flux) {
                SDL_DestroyAudioStream(flux);
                flux = nullptr;
            }
        }
        if (son.data) {
            SDL_free(son.data);
            son.data = nullptr;
            son.taille = 0;
        }
        son.index = 0;
    }

    void initialiserAudio(AppSDL& app)
    {
        app.audioDevice = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
        if (app.audioDevice == 0) {
            SDL_Log("Ouverture audio : %s", SDL_GetError());
            return;
        }

        chargerSon(app.audioDevice, app.sonTir, "tir.wav", 0.35f);
        chargerSon(app.audioDevice, app.sonTirEnnemi, "tirEnnemi.wav", 0.35f);
        chargerSon(app.audioDevice, app.sonJoueurHit, "joueurHit.wav", 0.5f);
        SDL_ResumeAudioDevice(app.audioDevice);
    }
}

bool initialiserSDL(AppSDL& app)
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return false;
    }

    if (!SDL_CreateWindowAndRenderer("Parinvaders", largeurFenetre,
        hauteurFenetre, 0, &app.fenetre, &app.rendu)) {
        SDL_Log("Fenetre : %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    app.imageProjectile = chargerImage(app.rendu, "projectiles.png");
    if (!app.imageProjectile) {
        quitterSDL(app);
        return false;
    }
    SDL_SetTextureScaleMode(app.imageProjectile, SDL_SCALEMODE_NEAREST);

    if (!chargerBackground(app.rendu, app.background)) {
        quitterSDL(app);
        return false;
    }

    app.imageJoueur = chargerImage(app.rendu, "joueur.png");
    if (!app.imageJoueur) {
        quitterSDL(app);
        return false;
    }

    app.imageFlamme = chargerImage(app.rendu, "flamme.png");
    if (!app.imageFlamme) {
        quitterSDL(app);
        return false;
    }
    SDL_SetTextureScaleMode(app.imageFlamme, SDL_SCALEMODE_NEAREST);

    app.imageEnnemis = chargerImage(app.rendu, "ennemis.png");
    if (!app.imageEnnemis) {
        quitterSDL(app);
        return false;
    }

    app.imageEnnemisHit = chargerImage(app.rendu, "ennemisHit.png");
    if (!app.imageEnnemisHit) {
        quitterSDL(app);
        return false;
    }

    app.imageVictoire = chargerImage(app.rendu, "victoire.png");
    if (!app.imageVictoire) {
        quitterSDL(app);
        return false;
    }

    app.imageDefaite = chargerImage(app.rendu, "defaite.png");
    if (!app.imageDefaite) {
        quitterSDL(app);
        return false;
    }

    app.imageBoss = chargerImage(app.rendu, "boss.png");
    initialiserAudio(app);
    return true;
}

void jouerSonTir(AppSDL& app)
{
    jouerSon(app.sonTir);
}

void jouerSonTirEnnemi(AppSDL& app)
{
    jouerSon(app.sonTirEnnemi);
}

void jouerSonJoueurHit(AppSDL& app)
{
    jouerSon(app.sonJoueurHit);
}

void quitterSDL(AppSDL& app)
{
    detruireSon(app.sonJoueurHit);
    detruireSon(app.sonTirEnnemi);
    detruireSon(app.sonTir);
    if (app.audioDevice != 0) {
        SDL_CloseAudioDevice(app.audioDevice);
        app.audioDevice = 0;
    }
    detruireTexture(app.imageBoss);
    detruireTexture(app.imageDefaite);
    detruireTexture(app.imageVictoire);
    detruireTexture(app.imageEnnemisHit);
    detruireTexture(app.imageEnnemis);
    detruireTexture(app.imageFlamme);
    detruireTexture(app.imageJoueur);
    detruireTexture(app.imageProjectile);
    detruireBackground(app.background);
    if (app.rendu) {
        SDL_DestroyRenderer(app.rendu);
        app.rendu = nullptr;
    }
    if (app.fenetre) {
        SDL_DestroyWindow(app.fenetre);
        app.fenetre = nullptr;
    }
    SDL_Quit();
}

void gererEvenements(Jeu& jeu, Background& background, bool& enCours)
{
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
                        chargerNiveau(jeu, background, 1, true);
                    }
                    else {
                        chargerNiveau(jeu, background, jeu.numeroNiveau, false);
                        jeu.tempsTransition = 0.0f;
                    }
                    jeu.dansMenu = false;
                }
            }
        }
    }
}
