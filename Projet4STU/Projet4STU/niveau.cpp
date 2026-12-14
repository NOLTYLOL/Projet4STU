#include "niveau.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

bool chargerNiveau(const std::string& chemin, Niveau& niveau)
{
    niveau = Niveau{};
    std::ifstream fichier(chemin);
    if (!fichier) {
        niveau.erreur = "Impossible d'ouvrir " + chemin;
        std::cout << niveau.erreur << std::endl;
        return false;
    }

    std::string ligne;
    int numeroLigne = 0;
    while (std::getline(fichier, ligne)) {
        numeroLigne++;
        std::istringstream flux(ligne);
        std::string motCle;
        if (!(flux >> motCle) || motCle[0] == '#') {
            continue;
        }

        if (motCle == "TITRE") {
            flux.get();
            std::getline(flux, niveau.titre);
            if (niveau.titre.empty()) {
                niveau.erreur = chemin + " - Ligne " + std::to_string(numeroLigne) + " : titre manquant.";
                std::cout << niveau.erreur << std::endl;
                return false;
            }
        }
        else if (motCle == "VITESSE") {
            if (!(flux >> niveau.vitesseDefilement) || niveau.vitesseDefilement <= 0.0f) {
                niveau.erreur = chemin + " - Ligne " + std::to_string(numeroLigne) + " : vitesse invalide.";
                std::cout << niveau.erreur << std::endl;
                return false;
            }
        }
        else if (motCle == "FIN") {
            if (!(flux >> niveau.fin) || niveau.fin <= 0.0f) {
                niveau.erreur = chemin + " - Ligne " + std::to_string(numeroLigne) + " : fin invalide.";
                std::cout << niveau.erreur << std::endl;
                return false;
            }
        }
        else if (motCle == "ENNEMI") {
            Apparition a;
            if (!(flux >> a.type >> a.distance >> a.vague)) {
                niveau.erreur = chemin + " - Ligne " + std::to_string(numeroLigne) + " : parametres ENNEMI manquants.";
                std::cout << niveau.erreur << std::endl;
                return false;
            }
            if (a.type < 0 || a.type > 2) {
                niveau.erreur = chemin + " - Ligne " + std::to_string(numeroLigne) + " : type " + std::to_string(a.type) + " inconnu. Utilisez 0 a 2.";
                std::cout << niveau.erreur << std::endl;
                return false;
            }
            if (a.distance < 0.0f) {
                niveau.erreur = chemin + " - Ligne " + std::to_string(numeroLigne) + " : distance negative.";
                std::cout << niveau.erreur << std::endl;
                return false;
            }
            if (a.vague < 0 || a.vague > 7) {
                niveau.erreur = chemin + " - Ligne " + std::to_string(numeroLigne) + " : vague " + std::to_string(a.vague) + " inconnue. Utilisez une vague de 0 a 7.";
                std::cout << niveau.erreur << std::endl;
                return false;
            }
            niveau.apparitions.push_back(a);
        }
        else {
            niveau.erreur = chemin + " - Ligne " + std::to_string(numeroLigne) + " : mot-cle inconnu (" + motCle + ").";
            std::cout << niveau.erreur << std::endl;
            return false;
        }
    }

    std::stable_sort(niveau.apparitions.begin(), niveau.apparitions.end(),
        [](const Apparition& a, const Apparition& b) {
            return a.distance < b.distance;
        });

    return true;
}
