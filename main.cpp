#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

namespace {

void titre(const std::string& texte) {
    std::cout << "\n=== " << texte << " ===\n";
}

void afficherRecapitulatif(const ParcInformatique& parc) {
    std::cout << std::fixed << std::setprecision(2)
              << "Nombre total d'equipements actifs en memoire : "
              << Equipement::getNbEquipementsActifs() << '\n'
              << "Cout total d'acquisition du parc : "
              << parc.calculerCoutTotalAcquisition() << " DH\n"
              << "Cout annuel global de maintenance : "
              << parc.calculerCoutTotalMaintenance() << " DH\n";
}

// Partie 2 : etats et regle de reforme.
void testEtats() {
    titre("TEST ETATS (Partie 2)");
    PosteTravail p("T-001", "Lenovo", "ThinkPad T14", 2024, 12000, "Windows 11", 16);
    Serveur s("T-002", "Dell", "R650", 2023, 60000, 8, 4.0, false);
    p.afficherInfos();
    s.afficherInfos();

    p.changerEtat(EtatEquipement::EN_MAINTENANCE);
    std::cout << "Etat : " << etatToString(p.getEtat()) << '\n';
    p.changerEtat(EtatEquipement::HORS_SERVICE);
    std::cout << "Etat : " << etatToString(p.getEtat()) << '\n';
    try {
        p.changerEtat(EtatEquipement::EN_SERVICE);
        std::cout << "ECHEC : remise en service acceptee\n";
    } catch (const std::logic_error& e) {
        std::cout << "Refus attendu : " << e.what() << '\n';
    }
}

// Partie 3 : compteur d'instances et copie.
void testCycleDeVie() {
    titre("TEST CYCLE DE VIE (Partie 3)");
    Equipement::activerTrace(true);
    std::cout << "Avant le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    {
        Serveur pile("T-003", "HPE", "ML30", 2022, 15000, 8, 2.0, false);
        auto tas = std::make_unique<PosteTravail>(
            "T-004", "HP", "EliteBook", 2025, 11000, "Ubuntu", 32);
        PosteTravail copie(*tas);
        std::cout << "Original #" << tas->getId() << ", copie #" << copie.getId() << '\n';
        std::cout << "Dans le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    }
    std::cout << "Apres le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    Equipement::activerTrace(false);
}

// Partie 4 : formules de maintenance et valeurs aux limites.
void verifier(const std::string& cas, const Equipement& e, double attendu) {
    const double obtenu = e.calculerCoutMaintenance();
    const double ecart = obtenu > attendu ? obtenu - attendu : attendu - obtenu;
    std::cout << std::fixed << std::setprecision(2)
              << (ecart < 1e-6 ? "[OK]    " : "[ECHEC] ") << cas
              << " : " << obtenu << " DH (attendu " << attendu << ")\n";
}

void testMaintenance() {
    titre("TEST MAINTENANCE (Partie 4)");
    verifier("Poste 32 Go", PosteTravail("M-1", "A", "B", 2024, 10000, "Linux", 32), 500);
    verifier("Poste 64 Go", PosteTravail("M-2", "A", "B", 2024, 10000, "Linux", 64), 525);
    verifier("Serveur 8 coeurs", Serveur("M-3", "A", "B", 2024, 50000, 8, 1, false), 5000);
    verifier("Serveur 16 coeurs", Serveur("M-4", "A", "B", 2024, 50000, 16, 1, false), 5000);
    verifier("Serveur 32 coeurs", Serveur("M-5", "A", "B", 2024, 50000, 32, 1, false), 5240);
    verifier("Reseau 1 Gbps",
             EquipementReseau("M-6", "A", "B", 2024, 10000, 24, 1, "10.0.0.1"), 700);
    verifier("Reseau 10 Gbps",
             EquipementReseau("M-7", "A", "B", 2024, 10000, 24, 10, "10.0.0.2"), 820);
    Serveur reforme("M-8", "A", "B", 2024, 50000, 32, 1, false);
    reforme.changerEtat(EtatEquipement::HORS_SERVICE);
    verifier("Serveur hors service", reforme, 0);
}

void testValeursInvalides() {
    titre("TEST VALEURS INVALIDES");
    const int avant = Equipement::getNbEquipementsActifs();
    auto essayer = [](const std::string& cas, const std::string& sn,
                      int annee, double prix, int ram) {
        try {
            PosteTravail p(sn, "A", "B", annee, prix, "Linux", ram);
            std::cout << "[ECHEC] " << cas << " accepte\n";
        } catch (const std::invalid_argument& e) {
            std::cout << "[OK]    " << cas << " : " << e.what() << '\n';
        }
    };
    essayer("Serie vide", "", 2024, 100, 8);
    essayer("Prix nul", "X-1", 2024, 0, 8);
    essayer("Annee 1980", "X-2", 1980, 100, 8);
    essayer("RAM nulle", "X-3", 2024, 100, 0);
    std::cout << "Compteur inchange : "
              << (Equipement::getNbEquipementsActifs() == avant ? "oui" : "non") << '\n';
}

// Partie 6 : scenario complet.
void scenarioComplet() {
    titre("SCENARIO COMPLET (Partie 6)");
    ParcInformatique parc;

    auto ajouter = [&parc](std::unique_ptr<Equipement> e) {
        const std::string sn = e->getNumeroSerie();
        const bool ok = parc.ajouterEquipement(std::move(e));
        std::cout << (ok ? "Ajoute : " : "Refuse (doublon) : ") << sn << '\n';
    };

    ajouter(std::make_unique<PosteTravail>(
        "DELL-2024-001", "Dell", "Latitude 5540", 2024, 14000, "Ubuntu 24.04 LTS", 64));
    ajouter(std::make_unique<PosteTravail>(
        "HP-2025-014", "HP", "EliteDesk 800", 2025, 9500, "Windows 11", 16));
    ajouter(std::make_unique<Serveur>(
        "HPE-SRV-104", "HPE", "ProLiant DL380", 2023, 65000, 32, 8.0, true));
    ajouter(std::make_unique<Serveur>(
        "DELL-SRV-207", "Dell", "PowerEdge R450", 2022, 48000, 16, 4.0, false));
    ajouter(std::make_unique<EquipementReseau>(
        "CSCO-SW-09", "Cisco", "Catalyst 9200", 2022, 22000, 48, 10.0, "192.168.10.1"));
    ajouter(std::make_unique<EquipementReseau>(
        "UBNT-AP-33", "Ubiquiti", "U6 Pro", 2024, 2000, 1, 2.5, "192.168.10.20"));

    titre("AJOUT D'UN DOUBLON");
    ajouter(std::make_unique<PosteTravail>(
        "DELL-2024-001", "Dell", "Latitude 5540", 2024, 14000, "Windows 11", 16));

    titre("AFFECTATION D'UN UTILISATEUR");
    Equipement* trouve = parc.rechercherParNumeroSerie("DELL-2024-001");
    const int idPoste = trouve != nullptr ? trouve->getId() : -1;
    // dynamic_cast : operation propre aux postes de travail.
    if (auto* poste = dynamic_cast<PosteTravail*>(parc.rechercherParId(idPoste))) {
        poste->affecterUtilisateur("M. Ben Abdellah");
        poste->afficherInfos();
    }

    titre("CHANGEMENTS D'ETAT");
    const int idServeur = parc.rechercherParNumeroSerie("HPE-SRV-104")->getId();
    const int idReseau = parc.rechercherParNumeroSerie("CSCO-SW-09")->getId();
    parc.modifierEtat(idServeur, EtatEquipement::EN_MAINTENANCE);
    parc.modifierEtat(idReseau, EtatEquipement::HORS_SERVICE);
    std::cout << "Maintenance du switch reforme : "
              << parc.rechercherParId(idReseau)->calculerCoutMaintenance() << " DH\n";
    try {
        parc.modifierEtat(idReseau, EtatEquipement::EN_MAINTENANCE);
    } catch (const std::logic_error& e) {
        std::cout << "Refus attendu : " << e.what() << '\n';
    }

    titre("INVENTAIRE COMPLET DU PARC INFORMATIQUE");
    parc.afficherInventaire();
    titre("EQUIPEMENTS EN SERVICE");
    parc.afficherParEtat(EtatEquipement::EN_SERVICE);
    titre("RECAPITULATIF FINANCIER");
    afficherRecapitulatif(parc);

    titre("SUPPRESSION");
    std::cout << "Suppression #" << idServeur << " : "
              << (parc.supprimerEquipement(idServeur) ? "reussie" : "introuvable") << '\n';
    std::cout << "Seconde suppression : "
              << (parc.supprimerEquipement(idServeur) ? "reussie" : "introuvable") << '\n';
    afficherRecapitulatif(parc);
}

}  // namespace

int main() {
    scenarioComplet();  // en premier : identifiants a partir de 1
    testEtats();
    testCycleDeVie();
    testMaintenance();
    testValeursInvalides();
    titre("FIN");
    std::cout << "Equipements actifs apres destruction du parc : "
              << Equipement::getNbEquipementsActifs() << '\n';
    return 0;
}
