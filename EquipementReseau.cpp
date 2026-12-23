#include "EquipementReseau.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& numeroSerie,
                                   const std::string& marque,
                                   const std::string& modele, int anneeAcquisition,
                                   double prixAchat, int nbPorts, double debitGbps,
                                   const std::string& adresseIP)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbPorts(nbPorts),
      debitGbps(debitGbps),
      adresseIP(adresseIP) {
    if (nbPorts <= 0) {
        throw std::invalid_argument("Le nombre de ports doit etre strictement positif");
    }
    if (!(debitGbps > 0)) {
        throw std::invalid_argument("Le debit doit etre strictement positif");
    }
}

int EquipementReseau::getNbPorts() const { return nbPorts; }
double EquipementReseau::getDebitGbps() const { return debitGbps; }
const std::string& EquipementReseau::getAdresseIP() const { return adresseIP; }

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }
    double cout = 0.07 * getPrixAchat();
    if (debitGbps >= 10.0) {
        cout += 5.0 * nbPorts;
    }
    return cout;
}

std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Details: Ports=" << nbPorts << " | Debit="
              << std::fixed << std::setprecision(1) << debitGbps
              << " Gbps | IP Admin=" << adresseIP << '\n';
}
