#include "jeu.h"
#include <algorithm>
#include <cmath>
#include <iostream>

namespace {
    Ennemi creerEnnemi(int type, float x, float y)
    {
        switch (type) {
        case 1:
            return Ennemi{ { x, y, 48.0f, 48.0f }, 2, 0.0f, TypeEnnemi::Rapide, 260.0f, 75 };
        case 2:
            return Ennemi{ { x, y, 80.0f, 80.0f }, 12, 0.0f, TypeEnnemi::Tank, 90.0f, 300 };
        default:
            return Ennemi{ { x, y, 64.0f, 64.0f }, 5, 0.0f, TypeEnnemi::Basique, 150.0f, 100 };
        }
    }
}

void recommencer(Jeu& jeu)
{
    Niveau sauvegarde = jeu.niveau;
    jeu = Jeu{};
    jeu.niveau = sauvegarde;
}

bool niveauTermine(const Jeu& jeu)
{
    if (!jeu.niveau.erreur.empty() || jeu.vies <= 0) return false;
    if (!jeu.aNiveauSuivant) {
        return jeu.boss.vaincu;
    }
    return jeu.distance >= jeu.niveau.fin
        && jeu.prochaine >= jeu.niveau.apparitions.size()
        && jeu.ennemis.empty();
}

bool victoire(const Jeu& jeu)
{
    return !jeu.aNiveauSuivant && niveauTermine(jeu);
}

bool defaite(const Jeu& jeu)
{
    return jeu.vies <= 0;
}

bool seRecouvrent(const Rectangle& ennemis, const Rectangle& projectile)
{
    if (ennemis.x < projectile.x + projectile.w && ennemis.x + ennemis.w > projectile.x &&
        ennemis.y < projectile.y + projectile.h && ennemis.y + ennemis.h > projectile.y) {


        return true;
    }
    return false;
}


void tirer(Jeu& jeu)
{
    if (jeu.dansMenu || victoire(jeu) || defaite(jeu)) return;
    if (jeu.cooldownTir > 0.0f) return;

    constexpr float w = 24.0f;
    constexpr float h = 16.0f;
    const float x = jeu.joueur.x + jeu.joueur.w - 6.0f;
    const float y = jeu.joueur.y + (jeu.joueur.h - h) * 0.5f;

    jeu.projectiles.push_back(Projectile{ { x, y, w, h }, 600.0f });
    jeu.cooldownTir = 0.1f;
}

void avancer(Jeu& jeu, float dx, float dy, float secondes)
{
    if (jeu.dansMenu) {
        jeu.tempsMenu += secondes;
        return;
    }
    if (victoire(jeu) || defaite(jeu)) {
        jeu.propulseurActif = false;
        jeu.projectiles.clear();
        return;
    }
    if (!jeu.niveau.erreur.empty()) return;

    constexpr float vitesse = 240.0f;
    Rectangle& joueur = jeu.joueur;
    const float longueur = std::sqrt(dx * dx + dy * dy);
    if (longueur > 0.0f) {
        joueur.x += dx / longueur * vitesse * secondes;
        joueur.y += dy / longueur * vitesse * secondes;
    }

    jeu.propulseurActif = (dx > 0.0f);
    if (jeu.propulseurActif) {
        jeu.tempsFlamme += secondes;
    }
    else {
        jeu.tempsFlamme = 0.0f;
    }

    joueur.x = std::clamp(joueur.x, 0.0f, largeurFenetre - joueur.w);
    joueur.y = std::clamp(joueur.y, 0.0f, hauteurFenetre - joueur.h);

    constexpr float frameNeutre = (nbFramesJoueur - 1) / 2.0f;
    constexpr float vitesseInclinaison = 18.0f;
    float cible = frameNeutre;
    if (dy < 0.0f) {
        cible = static_cast<float>(nbFramesJoueur - 1);
    } else if (dy > 0.0f) {
        cible = 0.0f;
    }

    const float pas = vitesseInclinaison * secondes;
    if (jeu.inclinaisonJoueur < cible) {
        jeu.inclinaisonJoueur = std::min(jeu.inclinaisonJoueur + pas, cible);
    } else if (jeu.inclinaisonJoueur > cible) {
        jeu.inclinaisonJoueur = std::max(jeu.inclinaisonJoueur - pas, cible);
    }
    jeu.cooldownTir = std::max(0.0f, jeu.cooldownTir - secondes);
    jeu.tempsInvincible = std::max(0.0f, jeu.tempsInvincible - secondes);
    jeu.tempsTransition = std::max(0.0f, jeu.tempsTransition - secondes);

    jeu.distance += jeu.niveau.vitesseDefilement * secondes;

    while (jeu.prochaine < jeu.niveau.apparitions.size() &&
           jeu.niveau.apparitions[jeu.prochaine].distance <= jeu.distance) {
        const Apparition& a = jeu.niveau.apparitions[jeu.prochaine];
        const float y = a.vague * (hauteurFenetre / 8.0f);
        jeu.ennemis.push_back(creerEnnemi(a.type, static_cast<float>(largeurFenetre), y));
        jeu.prochaine++;
    }

    for (Ennemi& ennemi : jeu.ennemis) {
        ennemi.tempsHit = std::max(0.0f, ennemi.tempsHit - secondes);
        ennemi.movement += secondes;
        ennemi.hitbox.x -= ennemi.vitesseX * secondes;
        if (ennemi.type == TypeEnnemi::Rapide) {
            ennemi.hitbox.y += std::sin(ennemi.movement * 5.0f) * 120.0f * secondes;
            ennemi.hitbox.y = std::clamp(ennemi.hitbox.y, 0.0f, hauteurFenetre - ennemi.hitbox.h);
        }
        if (jeu.tempsInvincible <= 0.0f && ennemi.hp > 0 && seRecouvrent(ennemi.hitbox, jeu.joueur)) {
            if (jeu.vies > 0) {
                jeu.vies -= 1;
            }
            jeu.tempsInvincible = 1.0f;
        }
    }

    for (Projectile& p : jeu.projectiles) {
        p.hitbox.x += p.vitesseX * secondes;
        p.hitbox.y += p.vitesseY * secondes;
    }

    if (!jeu.aNiveauSuivant && !jeu.departTour && !jeu.boss.vaincu
        && jeu.distance >= jeu.niveau.fin
        && jeu.prochaine >= jeu.niveau.apparitions.size()
        && jeu.ennemis.empty()) {
        jeu.departTour = true;
    }

    if (jeu.boss.actif) {
        Boss& boss = jeu.boss;
        boss.tempsHit = std::max(0.0f, boss.tempsHit - secondes);

        if (boss.hitbox.x > 465.0f) {
            boss.hitbox.x = std::max(465.0f, boss.hitbox.x - 180.0f * secondes);
        }
        else {
            const bool phase2 = (boss.hp <= boss.hpMax / 2);
            const float vitesseBossY = phase2 ? 130.0f : 75.0f;
            boss.hitbox.y += boss.directionY * vitesseBossY * secondes;

            if (boss.hitbox.y <= 60.0f) {
                boss.hitbox.y = 60.0f;
                boss.directionY = 1.0f;
            }
            else if (boss.hitbox.y >= hauteurFenetre - boss.hitbox.h - 20.0f) {
                boss.hitbox.y = hauteurFenetre - boss.hitbox.h - 20.0f;
                boss.directionY = -1.0f;
            }

            boss.cooldownTir -= secondes;
            if (boss.cooldownTir <= 0.0f) {
                const float tirX = boss.hitbox.x - 16.0f;
                if (!phase2) {
                    jeu.projectiles.push_back(Projectile{ { tirX, boss.hitbox.y + 45.0f, 24.0f, 16.0f }, -290.0f, 0.0f, 1, true });
                    jeu.projectiles.push_back(Projectile{ { tirX, boss.hitbox.y + 152.0f, 24.0f, 16.0f }, -290.0f, 0.0f, 1, true });
                    jeu.projectiles.push_back(Projectile{ { tirX, boss.hitbox.y + 260.0f, 24.0f, 16.0f }, -290.0f, 0.0f, 1, true });
                    boss.cooldownTir = 1.6f;
                }
                else {
                    const float centreY = boss.hitbox.y + boss.hitbox.h * 0.5f - 8.0f;
                    jeu.projectiles.push_back(Projectile{ { tirX, centreY, 24.0f, 16.0f }, -330.0f, -110.0f, 1, true });
                    jeu.projectiles.push_back(Projectile{ { tirX, centreY, 24.0f, 16.0f }, -330.0f, 0.0f, 1, true });
                    jeu.projectiles.push_back(Projectile{ { tirX, centreY, 24.0f, 16.0f }, -330.0f, 110.0f, 1, true });
                    boss.cooldownTir = 0.1f;
                }
            }
        }

        if (jeu.tempsInvincible <= 0.0f && boss.hp > 0 && seRecouvrent(boss.hitbox, jeu.joueur)) {
            if (jeu.vies > 0) {
                jeu.vies -= 1;
            }
            jeu.tempsInvincible = 1.0f;
        }
    }

    jeu.projectiles.erase(
        std::remove_if(jeu.projectiles.begin(), jeu.projectiles.end(),
            [&jeu](const Projectile& p) {
                if (p.hitbox.x > largeurFenetre || p.hitbox.x + p.hitbox.w < 0.0f
                    || p.hitbox.y > hauteurFenetre || p.hitbox.y + p.hitbox.h < 0.0f) {
                    return true;
                }
                if (p.ennemi) {
                    if (seRecouvrent(jeu.joueur, p.hitbox)) {
                        if (jeu.tempsInvincible <= 0.0f) {
                            if (jeu.vies > 0) {
                                jeu.vies -= 1;
                            }
                            jeu.tempsInvincible = 1.0f;
                        }
                        return true;
                    }
                    return false;
                }
                for (Ennemi& ennemi : jeu.ennemis) {
                    if (ennemi.hp > 0 && seRecouvrent(ennemi.hitbox, p.hitbox)) {
                        ennemi.hp -= p.damage;
                        ennemi.tempsHit = 0.05f;
                        if (ennemi.hp <= 0) {
                            jeu.score += ennemi.points;
                        }
                        return true;
                    }
                }
                if (jeu.boss.actif && jeu.boss.hp > 0 && seRecouvrent(jeu.boss.hitbox, p.hitbox)) {
                    jeu.boss.hp -= p.damage;
                    jeu.boss.tempsHit = 0.05f;
                    if (jeu.boss.hp <= 0) {
                        jeu.boss.hp = 0;
                        jeu.boss.actif = false;
                        jeu.boss.vaincu = true;
                        jeu.score += 1000;
                    }
                    return true;
                }
                return false;
            }),
        jeu.projectiles.end()
    );

    jeu.ennemis.erase(
        std::remove_if(jeu.ennemis.begin(), jeu.ennemis.end(),
            [](const Ennemi& e) { return e.hp <= 0 || e.hitbox.x + e.hitbox.w < 0.0f; }),
        jeu.ennemis.end()
    );
}

