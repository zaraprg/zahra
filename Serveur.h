#ifndef SERVEUR_H
#define SERVEUR_H

#include "Equipement.h"

class Serveur : public Equipement {
public:
    Serveur(const std::string& numeroSerie, const std::string& marque,
            const std::string& modele, int anneeAcquisition, double prixAchat,
            int nbCoeurs, double stockageTo, bool estVirtualise);

    int getNbCoeurs() const;
    double getStockageTo() const;
    bool getEstVirtualise() const;

    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    void afficherInfos() const override;

private:
    int nbCoeurs;
    double stockageTo;
    bool estVirtualise;
};

#endif
