#include "ParcInformatique.h"

#include <algorithm>
#include <iostream>
#include <utility>

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> equipement) {
    if (!equipement ||
        rechercherParNumeroSerie(equipement->getNumeroSerie()) != nullptr) {
        return false;
    }
    equipements.push_back(std::move(equipement));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& e : equipements) {
        if (e->getId() == id) {
            return e.get();
        }
    }
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& e : equipements) {
        if (e->getNumeroSerie() == sn) {
            return e.get();
        }
    }
    return nullptr;
}

bool ParcInformatique::modifierEtat(int id, EtatEquipement etat) {
    Equipement* e = rechercherParId(id);
    if (e == nullptr) {
        return false;
    }
    e->changerEtat(etat);
    return true;
}

bool ParcInformatique::supprimerEquipement(int id) {
    auto it = std::find_if(equipements.begin(), equipements.end(),
                           [id](const std::unique_ptr<Equipement>& e) {
                               return e->getId() == id;
                           });
    if (it == equipements.end()) {
        return false;
    }
    equipements.erase(it);  // unique_ptr libere la memoire
    return true;
}

void ParcInformatique::afficherInventaire() const {
    for (const auto& e : equipements) {
        e->afficherInfos();
        std::cout << std::string(80, '-') << '\n';
    }
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    for (const auto& e : equipements) {
        if (e->getEtat() == etat) {
            e->afficherInfos();
            std::cout << std::string(80, '-') << '\n';
        }
    }
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0.0;
    for (const auto& e : equipements) {
        total += e->getPrixAchat();
    }
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0.0;
    for (const auto& e : equipements) {
        total += e->calculerCoutMaintenance();
    }
    return total;
}
