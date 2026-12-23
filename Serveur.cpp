#include "Serveur.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

Serveur::Serveur(const std::string& numeroSerie, const std::string& marque,
                 const std::string& modele, int anneeAcquisition, double prixAchat,
                 int nbCoeurs, double stockageTo, bool estVirtualise)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbCoeurs(nbCoeurs),
      stockageTo(stockageTo),
      estVirtualise(estVirtualise) {
    if (nbCoeurs <= 0) {
        throw std::invalid_argument("Le nombre de coeurs doit etre strictement positif");
    }
    if (!(stockageTo > 0)) {
        throw std::invalid_argument("Le stockage doit etre strictement positif");
    }
}

int Serveur::getNbCoeurs() const { return nbCoeurs; }
double Serveur::getStockageTo() const { return stockageTo; }
bool Serveur::getEstVirtualise() const { return estVirtualise; }

double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }
    double cout = 0.10 * getPrixAchat();
    if (nbCoeurs > 16) {
        cout += 15.0 * (nbCoeurs - 16);
    }
    return cout;
}

std::string Serveur::getCategorie() const { return "Serveur"; }

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Details: CPU=" << nbCoeurs << " coeurs | Stockage="
              << std::fixed << std::setprecision(1) << stockageTo
              << " To | Virtualise=" << (estVirtualise ? "Oui" : "Non") << '\n';
}
