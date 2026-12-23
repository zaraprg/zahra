#include "Equipement.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;
bool Equipement::trace = false;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE:     return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE:   return "Hors service";
    }
    return "Inconnu";
}

Equipement::Equipement(const std::string& numeroSerie, const std::string& marque,
                       const std::string& modele, int anneeAcquisition,
                       double prixAchat)
    : id(0),
      numeroSerie(numeroSerie),
      marque(marque),
      modele(modele),
      anneeAcquisition(anneeAcquisition),
      prixAchat(prixAchat),
      etat(EtatEquipement::EN_SERVICE) {
    if (numeroSerie.empty()) {
        throw std::invalid_argument("Le numero de serie ne doit pas etre vide");
    }
    if (!(prixAchat > 0)) {
        throw std::invalid_argument("Le prix d'achat doit etre strictement positif");
    }
    if (anneeAcquisition < 1990) {
        throw std::invalid_argument("L'annee d'acquisition doit etre >= 1990");
    }
    // Apres validation : un objet refuse ne consomme ni id ni compteur.
    id = prochainId++;
    ++nbEquipementsActifs;
}

Equipement::Equipement(const Equipement& autre)
    : id(prochainId++),
      numeroSerie(autre.numeroSerie),
      marque(autre.marque),
      modele(autre.modele),
      anneeAcquisition(autre.anneeAcquisition),
      prixAchat(autre.prixAchat),
      etat(autre.etat) {
    ++nbEquipementsActifs;
}

Equipement::~Equipement() {
    --nbEquipementsActifs;
    if (trace) {
        std::cout << "  [trace] destruction de l'equipement #" << id << '\n';
    }
}

int Equipement::getId() const { return id; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie; }
const std::string& Equipement::getMarque() const { return marque; }
const std::string& Equipement::getModele() const { return modele; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }

void Equipement::setNumeroSerie(const std::string& valeur) {
    if (valeur.empty()) {
        throw std::invalid_argument("Le numero de serie ne doit pas etre vide");
    }
    numeroSerie = valeur;
}

void Equipement::setMarque(const std::string& valeur) { marque = valeur; }
void Equipement::setModele(const std::string& valeur) { modele = valeur; }

void Equipement::setPrixAchat(double valeur) {
    if (!(valeur > 0)) {
        throw std::invalid_argument("Le prix d'achat doit etre strictement positif");
    }
    prixAchat = valeur;
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat == EtatEquipement::HORS_SERVICE) {
        throw std::logic_error("Equipement reforme : changement d'etat refuse");
    }
    etat = nouvelEtat;
}

void Equipement::afficherInfos() const {
    std::cout << "[ID #" << id << "] " << getCategorie() << " | SN: " << numeroSerie
              << " | " << marque << ' ' << modele << " (" << anneeAcquisition << ")\n"
              << std::fixed << std::setprecision(2)
              << "  Etat: " << etatToString(etat)
              << " | Prix achat: " << prixAchat << " DH"
              << " | Maintenance/an: " << calculerCoutMaintenance() << " DH\n";
}

int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }
void Equipement::activerTrace(bool active) { trace = active; }
