#include "PosteTravail.h"

#include <iostream>
#include <stdexcept>

PosteTravail::PosteTravail(const std::string& numeroSerie, const std::string& marque,
                           const std::string& modele, int anneeAcquisition,
                           double prixAchat, const std::string& os, int ramGo,
                           const std::string& utilisateur)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      os(os),
      ramGo(ramGo),
      utilisateur(utilisateur) {
    if (ramGo <= 0) {
        throw std::invalid_argument("La RAM doit etre strictement positive");
    }
}

const std::string& PosteTravail::getOs() const { return os; }
int PosteTravail::getRamGo() const { return ramGo; }
const std::string& PosteTravail::getUtilisateur() const { return utilisateur; }

void PosteTravail::affecterUtilisateur(const std::string& nom) {
    utilisateur = nom.empty() ? "Non affecte" : nom;
}

double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }
    double cout = 0.05 * getPrixAchat();
    if (ramGo > 32) {
        cout += 25.0;
    }
    return cout;
}

std::string PosteTravail::getCategorie() const { return "Poste de travail"; }

void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Details: OS=" << os << " | RAM=" << ramGo
              << " Go | Utilisateur=" << utilisateur << '\n';
}
