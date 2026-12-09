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

    if (jeu.propulseurActif && imageFlamme) {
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
        SDL_Texture* textureEnnemi = (e.tempsHit > 0.0f && imageEnnemisHit) ? imageEnnemisHit : imageEnnemis;
        if (textureEnnemi) {
            const SDL_FRect destination{ e.hitbox.x, e.hitbox.y, e.hitbox.w, e.hitbox.h };
            if (!SDL_RenderTexture(rendu, textureEnnemi, nullptr, &destination)) {
                return false;
            }
        }
        else if (!remplir(rendu, e.hitbox, 255, 180, 65)) {
            return false;
        }
    }

    SDL_SetRenderScale(rendu, 2.0f, 2.0f);
    SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
	SDL_RenderDebugTextFormat(rendu, 11.0f, 11.0f, "Score : %d", jeu.score); //ouais on a ajouté de l'ombre pour que ça se voit mieux
    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
    SDL_RenderDebugTextFormat(rendu, 10.0f, 10.0f, "Score : %d", jeu.score);
    SDL_SetRenderScale(rendu, 2.0f, 2.0f);
    SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
    SDL_RenderDebugTextFormat(rendu, 151.0f, 11.0f, "Niveau : %s", jeu.niveau.titre.c_str());
    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
    SDL_RenderDebugTextFormat(rendu, 150.0f, 10.0f, "Niveau : %s", jeu.niveau.titre.c_str());
    SDL_SetRenderScale(rendu, 1.0f, 1.0f);

    return SDL_RenderPresent(rendu);
}