#ifndef POSTE_TRAVAIL_H
#define POSTE_TRAVAIL_H

#include "Equipement.h"

class PosteTravail : public Equipement {
public:
    PosteTravail(const std::string& numeroSerie, const std::string& marque,
                 const std::string& modele, int anneeAcquisition, double prixAchat,
                 const std::string& os, int ramGo,
                 const std::string& utilisateur = "Non affecte");

    const std::string& getOs() const;
    int getRamGo() const;
    const std::string& getUtilisateur() const;
    void affecterUtilisateur(const std::string& nom);

    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    void afficherInfos() const override;

private:
    std::string os;
    int ramGo;
    std::string utilisateur;
};

#endif
