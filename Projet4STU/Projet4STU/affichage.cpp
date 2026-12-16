#include "affichage.h"
#include <algorithm>
#include <cmath>

namespace {
    bool remplir(SDL_Renderer* rendu, const Rectangle& r,
        Uint8 rouge, Uint8 vert, Uint8 bleu)
    {
        const SDL_FRect zone{ r.x, r.y, r.w, r.h };
        return SDL_SetRenderDrawColor(rendu, rouge, vert, bleu, 255)
            && SDL_RenderFillRect(rendu, &zone);
    }

    void dessinerFlecheMenu(SDL_Renderer* rendu, float x, float y)
    {
        remplir(rendu, { x, y + 5.0f, 22.0f, 8.0f }, 220, 25, 25);
        remplir(rendu, { x + 18.0f, y, 4.0f, 18.0f }, 220, 25, 25);
        remplir(rendu, { x + 22.0f, y + 2.0f, 4.0f, 14.0f }, 220, 25, 25);
        remplir(rendu, { x + 26.0f, y + 4.0f, 4.0f, 10.0f }, 220, 25, 25);
        remplir(rendu, { x + 30.0f, y + 6.0f, 4.0f, 6.0f }, 220, 25, 25);
        remplir(rendu, { x + 34.0f, y + 8.0f, 3.0f, 2.0f }, 220, 25, 25);

        remplir(rendu, { x + 3.0f, y + 7.0f, 18.0f, 4.0f }, 255, 255, 255);
        remplir(rendu, { x + 21.0f, y + 5.0f, 3.0f, 8.0f }, 255, 255, 255);
        remplir(rendu, { x + 24.0f, y + 7.0f, 4.0f, 4.0f }, 255, 255, 255);
    }
}

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu, const Background& background,
    SDL_Texture* imageJoueur, SDL_Texture* imageEnnemis, SDL_Texture* imageFlamme,
    SDL_Texture* imageProjectile, SDL_Texture* imageEnnemisHit,
    SDL_Texture* imageVictoire, SDL_Texture* imageDefaite, SDL_Texture* imageBoss)
{
    if (!SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255) ||
        !SDL_RenderClear(rendu)) {
        return false;
    }
    if (!dessinerBackground(rendu, background)) {
        return false;
    }

    if (jeu.dansMenu) {
        remplir(rendu, { 210.0f, 175.0f, 380.0f, 230.0f }, 0, 0, 0);
        remplir(rendu, { 220.0f, 191.0f, 360.0f, 198.0f }, 255, 255, 255);

        const bool curseurVisible = (static_cast<int>(jeu.tempsMenu * 2.5f) % 2 == 0);

        if (jeu.dansOptions) {
            SDL_SetRenderDrawColor(rendu, 220, 25, 25, 255);
            SDL_SetRenderScale(rendu, 2.0f, 2.0f);
            SDL_RenderDebugTextFormat(rendu, 122.0f, 104.0f, "Controles");
            SDL_SetRenderScale(rendu, 1.0f, 1.0f);

            SDL_SetRenderDrawColor(rendu, 20, 20, 20, 255);
            SDL_RenderDebugTextFormat(rendu, 245.0f, 245.0f, "ZQSD : Deplacer le vaisseau");
            SDL_RenderDebugTextFormat(rendu, 245.0f, 268.0f, "ESPACE      : Tirer");
            SDL_RenderDebugTextFormat(rendu, 245.0f, 291.0f, "R           : Recharger le niveau");
            SDL_RenderDebugTextFormat(rendu, 245.0f, 314.0f, "ECHAP       : Retour au menu/pause");

            if (curseurVisible) {
                dessinerFlecheMenu(rendu, 276.0f, 347.0f);
            }
            SDL_SetRenderDrawColor(rendu, 220, 25, 25, 255);
            SDL_SetRenderScale(rendu, 2.0f, 2.0f);
            SDL_RenderDebugTextFormat(rendu, 170.0f, 174.0f, "Retour");
            SDL_SetRenderScale(rendu, 1.0f, 1.0f);
        }
        else {
            if (curseurVisible) {
                dessinerFlecheMenu(rendu, 276.0f, 231.0f + static_cast<float>(jeu.choixMenu) * 40.0f);
            }

            SDL_SetRenderDrawColor(rendu, 220, 25, 25, 255);
            SDL_SetRenderScale(rendu, 2.0f, 2.0f);
            SDL_RenderDebugTextFormat(rendu, 170.0f, 116.0f, "Demarrer");
            SDL_RenderDebugTextFormat(rendu, 170.0f, 136.0f, "Controles");
            SDL_RenderDebugTextFormat(rendu, 170.0f, 156.0f, "Quitter");
            SDL_SetRenderScale(rendu, 1.0f, 1.0f);
        }

        return SDL_RenderPresent(rendu);
    }

    const bool afficherJoueur = (jeu.tempsInvincible <= 0.0f)
        || (static_cast<int>(jeu.tempsInvincible * 10.0f) % 2 == 0);

    if (afficherJoueur && jeu.propulseurActif && imageFlamme) {
        constexpr int colsFlamme = 10;
        constexpr int rowsFlamme = 6;
        constexpr int totalFramesFlamme = colsFlamme * rowsFlamme;
        constexpr float cellW = 84.0f;
        constexpr float cellH = 9.0f;
        constexpr float offsetY = 9.0f;

        const int frame = static_cast<int>(jeu.tempsFlamme * 24.0f) % totalFramesFlamme;
        const int col = frame % colsFlamme;
        const int row = frame / colsFlamme;

        const SDL_FRect srcFlamme{
            static_cast<float>(col) * cellW,
            offsetY + static_cast<float>(row) * cellH,
            cellW,
            cellH
        };
        const float w = 70.0f;
        const float h = 10.0f;
        const float centreY = jeu.joueur.y + jeu.joueur.h * 0.52f;
        const float baseX = jeu.joueur.x + 9.0f;
        const SDL_FRect destFlamme{
            baseX - w,
            centreY - h * 0.5f,
            w,
            h
        };
        if (!SDL_RenderTexture(rendu, imageFlamme, &srcFlamme, &destFlamme)) {
            return false;
        }
    }

    if (afficherJoueur) {
        if (imageJoueur) {
            float largeurTexture = 0.0f;
            float hauteurTexture = 0.0f;
            if (!SDL_GetTextureSize(imageJoueur, &largeurTexture, &hauteurTexture)) {
                return false;
            }
            const int frame = std::clamp(
                static_cast<int>(std::lround(jeu.inclinaisonJoueur)),
                0,
                nbFramesJoueur - 1
            );
            const float largeurFrame = largeurTexture / static_cast<float>(nbFramesJoueur);
            const SDL_FRect source{
                static_cast<float>(frame) * largeurFrame,
                0.0f,
                largeurFrame,
                hauteurTexture
            };
            const SDL_FRect destination{ jeu.joueur.x, jeu.joueur.y, jeu.joueur.w, jeu.joueur.h };
            if (!SDL_RenderTexture(rendu, imageJoueur, &source, &destination)) {
                return false;
            }
        }
        else if (!remplir(rendu, jeu.joueur, 255, 180, 65)) {
            return false;
        }
    }

    for (const Projectile& p : jeu.projectiles) {
        if (imageProjectile) {
            if (p.ennemi) {
                SDL_SetTextureColorMod(imageProjectile, 255, 70, 70);
            }
            const SDL_FRect dest{ p.hitbox.x, p.hitbox.y, p.hitbox.w, p.hitbox.h };
            const bool ok = SDL_RenderTexture(rendu, imageProjectile, nullptr, &dest);
            if (p.ennemi) {
                SDL_SetTextureColorMod(imageProjectile, 255, 255, 255);
            }
            if (!ok) {
                return false;
            }
        }
        else if (!remplir(rendu, p.hitbox, p.ennemi ? 255 : 255, p.ennemi ? 70 : 255, p.ennemi ? 70 : 100)) {
            return false;
        }
    }
    for (const Projectile& p : jeu.projectilesEnnemis) {
        if (imageProjectile) {
            SDL_SetTextureColorMod(imageProjectile, 255, 90, 90);
            const SDL_FRect dest{ p.hitbox.x, p.hitbox.y, p.hitbox.w, p.hitbox.h };
            const bool ok = SDL_RenderTexture(rendu, imageProjectile, nullptr, &dest);
            SDL_SetTextureColorMod(imageProjectile, 255, 255, 255);
            if (!ok) {
                return false;
            }
        }
        else if (!remplir(rendu, p.hitbox, 255, 90, 90)) {
            return false;
        }
    }
    for (const Ennemi& e : jeu.ennemis) {
        const bool enHit = (e.tempsHit > 0.0f && imageEnnemisHit);
        SDL_Texture* textureEnnemi = enHit ? imageEnnemisHit : imageEnnemis;

        Uint8 r = 255, g = 255, b = 255;
        if (!enHit) {
            switch (e.type) {
            case TypeEnnemi::Rapide: r = 100; g = 220; b = 255; break;
            case TypeEnnemi::Tank:   r = 255; g = 110; b = 90;  break;
            case TypeEnnemi::Basique:
            default: break;
            }
        }

        if (textureEnnemi) {
            SDL_SetTextureColorMod(textureEnnemi, r, g, b);
            const SDL_FRect destination{ e.hitbox.x, e.hitbox.y, e.hitbox.w, e.hitbox.h };
            const bool ok = SDL_RenderTexture(rendu, textureEnnemi, nullptr, &destination);
            SDL_SetTextureColorMod(textureEnnemi, 255, 255, 255);
            if (!ok) {
                return false;
            }
        }
        else if (!remplir(rendu, e.hitbox, r, g, b)) {
            return false;
        }
    }

    if (jeu.boss.actif) {
        const Boss& boss = jeu.boss;
        Uint8 r = 255, g = 255, b = 255;
        if (boss.tempsHit > 0.0f) {
            r = 255; g = 80; b = 80;
        }
        else if (boss.hitbox.x <= 465.0f && boss.cooldownTir < 0.4f) {
            r = 255; g = 230; b = 80;
        }
        else if (boss.hp <= boss.hpMax / 2) {
            r = 255; g = 145; b = 145;
        }

        if (imageBoss) {
            float texW = boss.hitbox.w;
            float texH = boss.hitbox.h;
            SDL_GetTextureSize(imageBoss, &texW, &texH);
            const float destH = boss.hitbox.h;
            const float destW = (texH > 0.0f) ? (destH * (texW / texH)) : boss.hitbox.w;
            const float destX = boss.hitbox.x + (boss.hitbox.w - destW) * 0.5f;

            SDL_SetTextureColorMod(imageBoss, r, g, b);
            const SDL_FRect destBoss{ destX, boss.hitbox.y, destW, destH };
            const bool ok = SDL_RenderTexture(rendu, imageBoss, nullptr, &destBoss);
            SDL_SetTextureColorMod(imageBoss, 255, 255, 255);
            if (!ok) {
                return false;
            }
        }
        else if (!remplir(rendu, boss.hitbox, r, g, b)) {
            return false;
        }
    }

    int progression = 0;
    if (jeu.niveau.fin > 0.0f) {
        progression = std::clamp(static_cast<int>((jeu.distance / jeu.niveau.fin) * 100.0f), 0, 100);
    }

    SDL_SetRenderScale(rendu, 2.0f, 2.0f);

    SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
    SDL_RenderDebugTextFormat(rendu, 11.0f, 9.0f, "Score : %d", jeu.score);
    SDL_RenderDebugTextFormat(rendu, 141.0f, 9.0f, "Vies : %d", jeu.vies);
    SDL_RenderDebugTextFormat(rendu, 241.0f, 9.0f, "Progression : %d%%", progression);
    SDL_RenderDebugTextFormat(rendu, 11.0f, 23.0f, "Niveau : %s", jeu.niveau.titre.c_str());

    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
    SDL_RenderDebugTextFormat(rendu, 10.0f, 8.0f, "Score : %d", jeu.score);
    SDL_RenderDebugTextFormat(rendu, 140.0f, 8.0f, "Vies : %d", jeu.vies);
    SDL_RenderDebugTextFormat(rendu, 240.0f, 8.0f, "Progression : %d%%", progression);
    SDL_RenderDebugTextFormat(rendu, 10.0f, 22.0f, "Niveau : %s", jeu.niveau.titre.c_str());

    SDL_SetRenderScale(rendu, 1.0f, 1.0f);

    if (jeu.boss.actif && jeu.boss.hpMax > 0) {
        const float ratioBoss = std::clamp(static_cast<float>(jeu.boss.hp) / static_cast<float>(jeu.boss.hpMax), 0.0f, 1.0f);
        remplir(rendu, { 397.0f, 44.0f, 244.0f, 16.0f }, 0, 0, 0);
        remplir(rendu, { 400.0f, 46.0f, 240.0f, 12.0f }, 60, 25, 25);
        remplir(rendu, { 400.0f, 46.0f, 240.0f * ratioBoss, 12.0f }, 255, 0, 50);
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderDebugTextFormat(rendu, 258.0f, 48.0f, "BOSS");
    }

    if (jeu.tempsTransition > 0.0f) {
        SDL_SetRenderScale(rendu, 3.0f, 3.0f);
        SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
        SDL_RenderDebugTextFormat(rendu, 96.0f, 86.0f, "VAGUE %d !", jeu.numeroNiveau);
        SDL_SetRenderDrawColor(rendu, 255, 230, 80, 255);
        SDL_RenderDebugTextFormat(rendu, 95.0f, 85.0f, "VAGUE %d !", jeu.numeroNiveau);
        SDL_SetRenderScale(rendu, 1.0f, 1.0f);
    }

    if (!jeu.niveau.erreur.empty()) {
        remplir(rendu, { 40.0f, 240.0f, 720.0f, 90.0f }, 45, 15, 20);
        SDL_SetRenderDrawColor(rendu, 255, 120, 120, 255);
        SDL_RenderDebugTextFormat(rendu, 56.0f, 265.0f, "%s", jeu.niveau.erreur.c_str());
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderDebugTextFormat(rendu, 56.0f, 295.0f, "Corrigez le fichier puis appuyez sur R pour recharger.");
    }

    if (victoire(jeu)) {
        if (imageVictoire) {
            const SDL_FRect pleinEcran{ 0.0f, 0.0f, static_cast<float>(largeurFenetre), static_cast<float>(hauteurFenetre) };
            if (!SDL_RenderTexture(rendu, imageVictoire, nullptr, &pleinEcran)) {
                return false;
            }
        }
        else {
            remplir(rendu, { 0.0f, 0.0f, static_cast<float>(largeurFenetre), static_cast<float>(hauteurFenetre) }, 255, 255, 255);
        }

        SDL_SetRenderScale(rendu, 2.0f, 2.0f);
        SDL_SetRenderDrawColor(rendu, 25, 160, 55, 255);
        SDL_RenderDebugTextFormat(rendu, 128.0f, 264.0f, "Score final : %d", jeu.score);
        SDL_SetRenderScale(rendu, 1.0f, 1.0f);
        SDL_SetRenderDrawColor(rendu, 40, 40, 40, 255);
        SDL_RenderDebugTextFormat(rendu, 280.0f, 568.0f, "R : Rejouer   |   ECHAP : Menu");
    }
    else if (defaite(jeu)) {
        if (imageDefaite) {
            const SDL_FRect pleinEcran{ 0.0f, 0.0f, static_cast<float>(largeurFenetre), static_cast<float>(hauteurFenetre) };
            if (!SDL_RenderTexture(rendu, imageDefaite, nullptr, &pleinEcran)) {
                return false;
            }
        }
        else {
            remplir(rendu, { 0.0f, 0.0f, static_cast<float>(largeurFenetre), static_cast<float>(hauteurFenetre) }, 255, 255, 255);
        }

        SDL_SetRenderScale(rendu, 2.0f, 2.0f);
        SDL_SetRenderDrawColor(rendu, 210, 30, 30, 255);
        SDL_RenderDebugTextFormat(rendu, 128.0f, 264.0f, "Score final : %d", jeu.score);
        SDL_SetRenderScale(rendu, 1.0f, 1.0f);
        SDL_SetRenderDrawColor(rendu, 40, 40, 40, 255);
        SDL_RenderDebugTextFormat(rendu, 280.0f, 568.0f, "R : Rejouer   |   ECHAP : Menu");
    }

    if (jeu.enPause) {
        remplir(rendu, { 210.0f, 175.0f, 380.0f, 230.0f }, 0, 0, 0);
        remplir(rendu, { 220.0f, 191.0f, 360.0f, 198.0f }, 255, 255, 255);

        const bool curseurVisible = (static_cast<int>(jeu.tempsMenu * 2.5f) % 2 == 0);
        if (curseurVisible) {
            dessinerFlecheMenu(rendu, 276.0f, 231.0f + static_cast<float>(jeu.choixPause) * 40.0f);
        }

        SDL_SetRenderDrawColor(rendu, 220, 25, 25, 255);
        SDL_SetRenderScale(rendu, 2.0f, 2.0f);
        SDL_RenderDebugTextFormat(rendu, 170.0f, 116.0f, "Continuer");
        SDL_RenderDebugTextFormat(rendu, 170.0f, 136.0f, "Recommencer");
        SDL_RenderDebugTextFormat(rendu, 170.0f, 156.0f, "Menu");
        SDL_SetRenderScale(rendu, 1.0f, 1.0f);
    }

    return SDL_RenderPresent(rendu);
}
