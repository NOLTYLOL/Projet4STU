#pragma once
#include <string>
#include <vector>

struct Apparition {
    int type = 0;
    float distance = 0.0f;
    int vague = 0;
};

struct Niveau {
    std::string titre;
    float vitesseDefilement = 200.0f;
    float fin = 0.0f;
    std::vector<Apparition> apparitions;
    std::string erreur;
};

bool chargerNiveau(const std::string& chemin, Niveau& niveau);
