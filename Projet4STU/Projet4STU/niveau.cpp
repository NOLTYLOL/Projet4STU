#include "niveau.h"
#include <algorithm>
#include <fstream>

bool chargerNiveau(const std::string& chemin, Niveau& niveau)
{
    std::ifstream fichier(chemin);
    if (!fichier) {
        return false;
    }

    niveau = Niveau{};
    std::string motCle;
    while (fichier >> motCle) {
        if (motCle[0] == '#') {
            std::string commentaire;
            std::getline(fichier, commentaire);
        }
        else if (motCle == "TITRE") {
            fichier.get();
            std::getline(fichier, niveau.titre);
        }
        else if (motCle == "VITESSE") {
            fichier >> niveau.vitesseDefilement;
        }
        else if (motCle == "FIN") {
            fichier >> niveau.fin;
        }
        else if (motCle == "ENNEMI") {
            Apparition a;
            if (fichier >> a.type >> a.distance >> a.vague) {
                a.vague = std::clamp(a.vague, 0, 7);
                niveau.apparitions.push_back(a);
            }
        }
    }

    return true;
}
