#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H

#include <string>

enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };

std::string etatToString(EtatEquipement etat);

// Classe de base abstraite de tous les materiels du parc.
class Equipement {
public:
    Equipement(const std::string& numeroSerie, const std::string& marque,
               const std::string& modele, int anneeAcquisition, double prixAchat);
    // La copie recoit un nouvel identifiant.
    Equipement(const Equipement& autre);
    // Affectation interdite : elle ecraserait l'identifiant.
    Equipement& operator=(const Equipement&) = delete;
    virtual ~Equipement();

    int getId() const;
    const std::string& getNumeroSerie() const;
    const std::string& getMarque() const;
    const std::string& getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;

    // Les setters levent std::invalid_argument si la valeur est invalide.
    void setNumeroSerie(const std::string& numeroSerie);
    void setMarque(const std::string& marque);
    void setModele(const std::string& modele);
    void setPrixAchat(double prixAchat);
    // Leve std::logic_error si l'equipement est deja HORS_SERVICE.
    void changerEtat(EtatEquipement nouvelEtat);

    virtual double calculerCoutMaintenance() const = 0;
    virtual std::string getCategorie() const = 0;
    virtual void afficherInfos() const;

    static int getNbEquipementsActifs();
    static void activerTrace(bool active);

private:
    int id;
    std::string numeroSerie;
    std::string marque;
    std::string modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;

    static int prochainId;
    static int nbEquipementsActifs;
    static bool trace;
};

#endif
