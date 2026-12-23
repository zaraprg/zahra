#ifndef PARC_INFORMATIQUE_H
#define PARC_INFORMATIQUE_H

#include <memory>
#include <string>
#include <vector>

#include "Equipement.h"

// Possede les equipements (composition). Non copiable grace a unique_ptr.
class ParcInformatique {
public:
    // Retourne false si le pointeur est nul ou le numero de serie deja present.
    bool ajouterEquipement(std::unique_ptr<Equipement> equipement);

    // Pointeurs non proprietaires, nullptr si introuvable.
    Equipement* rechercherParId(int id) const;
    Equipement* rechercherParNumeroSerie(const std::string& sn) const;

    // Retourne false si introuvable ; propage std::logic_error si reforme.
    bool modifierEtat(int id, EtatEquipement etat);
    bool supprimerEquipement(int id);

    void afficherInventaire() const;
    void afficherParEtat(EtatEquipement etat) const;

    double calculerCoutTotalAcquisition() const;
    double calculerCoutTotalMaintenance() const;

private:
    std::vector<std::unique_ptr<Equipement>> equipements;
};

#endif
