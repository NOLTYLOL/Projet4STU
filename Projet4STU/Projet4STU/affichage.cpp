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
}

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu, const Background& background,
    SDL_Texture* imageJoueur, SDL_Texture* imageEnnemis, SDL_Texture* imageFlamme,
    SDL_Texture* imageProjectile, SDL_Texture* imageEnnemisHit)
{
    if (!SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255) ||
        !SDL_RenderClear(rendu)) {
        return false;
    }
    if (!dessinerBackground(rendu, background)) {
        return false;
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
            const SDL_FRect dest{ p.hitbox.x, p.hitbox.y, p.hitbox.w, p.hitbox.h };
            if (!SDL_RenderTexture(rendu, imageProjectile, nullptr, &dest)) {
                return false;
            }
        }
        else if (!remplir(rendu, p.hitbox, 255, 255, 100)) {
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

    if (!jeu.niveau.erreur.empty()) {
        remplir(rendu, { 40.0f, 240.0f, 720.0f, 90.0f }, 45, 15, 20);
        SDL_SetRenderDrawColor(rendu, 255, 120, 120, 255);
        SDL_RenderDebugTextFormat(rendu, 56.0f, 265.0f, "%s", jeu.niveau.erreur.c_str());
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderDebugTextFormat(rendu, 56.0f, 295.0f, "Corrigez le fichier puis appuyez sur R pour recharger.");
    }

    return SDL_RenderPresent(rendu);
}
