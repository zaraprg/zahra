# TP4 : Système de gestion d'un parc informatique (C++17)

Module : Programmation C avancée et complexité. Niveau : CI 1. Année 2026-2027.
Nom / groupe : ______________________

## Partie 1 : Analyse et modélisation

### 1.1 C modulaire et C++ orienté objet

**a) Représentation en C.** Deux choix sont possibles :

- Une `struct` avec un champ `type` et une `union` des données propres. Le compilateur ne vérifie pas que le membre lu correspond au `type` : lire `u.serveur.nbCoeurs` sur un poste donne une valeur incohérente. Chaque traitement doit refaire un `switch`.
- Trois structures distinctes. Les champs communs et le code sont dupliqués, et il faut trois collections ou des pointeurs `void*`, sans contrôle de type.

Dans les deux cas, la mémoire des chaînes et des tableaux est gérée à la main (fuites, double libération, pointeurs invalides).

**b) Coût de maintenance.** Une fonction unique avec `switch (e->type)`. Ajouter un onduleur oblige à modifier l'énumération, l'union, ce `switch` et tous les autres. Un cas oublié peut passer inaperçu à la compilation, avec un risque de régression sur le code déjà validé.

**c) Encapsulation.** En C, tant que la structure est visible, tout code peut écrire `e.etat = EN_SERVICE` sur un matériel réformé. (Un type opaque limite ce risque, mais reste une discipline à organiser.) En C++, `etat` est privé : la seule voie de modification est `changerEtat()`, qui lève `std::logic_error` si l'équipement est `HORS_SERVICE`.

### 1.2 Classes et responsabilités

| Classe | Rôle | Attributs | Services principaux |
|---|---|---|---|
| `Equipement` (abstraite) | Données et règles communes | id, numeroSerie, marque, modele, anneeAcquisition, prixAchat, etat | getters, setters validés, `changerEtat`, `afficherInfos`, `calculerCoutMaintenance`, `getCategorie` |
| `PosteTravail` | Poste fixe ou portable | os, ramGo, utilisateur | `affecterUtilisateur`, coût, affichage |
| `Serveur` | Hébergement et calcul | nbCoeurs, stockageTo, estVirtualise | coût, affichage |
| `EquipementReseau` | Interconnexion | nbPorts, debitGbps, adresseIP | coût, affichage |
| `ParcInformatique` | Gestion de la collection | vecteur de `unique_ptr<Equipement>` | ajout, recherche, suppression, état, affichage, totaux |

### 1.3 Schéma

Voir `conception.txt`. Les trois catégories héritent publiquement de `Equipement`. `ParcInformatique` est liée aux équipements par une **composition** : elle les possède, et les détruit avec elle.

## Partie 2 : Encapsulation

**2.2 Getters `const`.** Tous les getters sont `const`, car ils ne modifient pas l'objet. Cela permet de les appeler sur un objet ou une référence constante, et le compilateur interdit toute modification accidentelle.

**Refus de réactivation.** Choix retenu : lever `std::logic_error` pour tout changement d'état d'un équipement `HORS_SERVICE`. L'appelant ne peut pas ignorer l'erreur en silence.

**2.3 Pas de `setId`.** L'identifiant unique et stable est un invariant de la classe, établi à la construction. Un `setId` public permettrait de créer des doublons et fausserait la recherche et la suppression. Pour la même raison, l'opérateur d'affectation est supprimé (`= delete`).

## Partie 3 : Cycle de vie

**3.4 Liste d'initialisation ou affectation.** La liste d'initialisation construit directement chaque attribut avec sa valeur. Une affectation dans le corps intervient après que l'attribut a déjà été initialisé (par défaut pour un objet), ce qui ajoute une étape. La liste est obligatoire notamment pour :

1. un attribut `const` ;
2. un attribut référence ;

et aussi pour un attribut sans constructeur par défaut, ou une classe mère sans constructeur par défaut (cas de `Equipement` ici).

**Choix d'implémentation.** L'id est attribué après validation : un objet `Equipement` refusé ne consomme ni identifiant ni compteur. Si la validation échoue dans une classe dérivée, le destructeur de la base rétablit le compteur, mais l'identifiant reste consommé.

## Partie 4 : Héritage

**4.4 `protected`.** Un membre `protected` est accessible dans la classe et ses dérivées, mais pas depuis l'extérieur. Des attributs `protected` permettraient à une classe dérivée de contourner les validations (par exemple remettre `etat` à `EN_SERVICE`) et la rendraient dépendante de la représentation interne. On garde donc les attributs `private` et on passe par des accesseurs. Ici, les getters publics suffisent.

## Partie 5 : Polymorphisme

**5.2 Destructeur non virtuel.** Détruire un `Serveur` via un `Equipement*` dont le destructeur n'est pas virtuel est un **comportement indéfini**. En pratique, souvent, le destructeur de `Serveur` n'est pas appelé et les ressources propres à la classe dérivée ne sont pas libérées, mais rien n'est garanti. Cela vaut aussi avec `std::unique_ptr<Equipement>`.

**5.4 Ajout d'une imprimante réseau.** `ParcInformatique` ne change pas. On crée `ImprimanteReseau.h/.cpp`, héritant de `Equipement` et redéfinissant `calculerCoutMaintenance`, `getCategorie` et `afficherInfos`. Le gestionnaire ne connaît que la classe de base : il est ouvert à l'extension et fermé à la modification. Seul le code qui crée les objets (ici `main.cpp`) utilise le nouveau type.

## Partie 6 : Tests, complexité et synthèse

**Organisation des tests.** `Equipement` étant abstraite dans la version finale, les tests des parties 2 et 3 utilisent des classes dérivées. Les traces sont dans `traces_execution.txt`.

### 6.2 Complexité

**a) Pire cas avec `std::vector`**

| Opération | Complexité | Raison |
|---|---|---|
| `ajouterEquipement` | O(n) | contrôle d'unicité du numéro de série (plus une réallocation éventuelle, O(n)) |
| `rechercherParId` | O(n) | recherche linéaire |
| `supprimerEquipement` | O(n) | recherche puis décalage |
| `calculerCoutTotalMaintenance` | O(n) | n appels en O(1) |

Les longueurs des chaînes sont considérées comme bornées.

**b) n = 500 000.** `std::unordered_map<int, std::unique_ptr<Equipement>>` : recherche par id en O(1) en moyenne (O(n) au pire). `std::map` garantit O(log n) et conserve l'ordre des identifiants. On recommande `unordered_map`. Un `std::unordered_set<std::string>` des numéros de série rendrait aussi le contrôle d'unicité O(1) en moyenne.

**c) Appel virtuel et parcours.** L'appel virtuel est un surcoût constant par objet (une indirection par la vtable), indépendant de n. Le coût du parcours croît avec n. n appels virtuels restent en O(n).

### 6.3 Synthèse

**Sécurité des données.** En C, les champs d'une structure visible sont modifiables partout et les règles dépendent de la discipline du programmeur. En C++, les attributs privés et les méthodes validées font respecter les invariants (prix positif, réforme définitive).

**Lisibilité.** En C, les traitements sont des fonctions avec des `switch` sur le type, dispersés dans le code. En C++, chaque classe regroupe ses données et ses règles ; le gestionnaire traite tous les matériels de la même façon.

**Gestion de la mémoire.** En C, chaque `malloc` exige un `free` explicite, y compris sur les chemins d'erreur. En C++, `std::string`, `std::vector` et `std::unique_ptr` libèrent automatiquement les ressources (principe RAII).

**Évolution.** En C, un nouveau type impose de modifier le code existant. En C++, on ajoute une classe dérivée sans toucher à `ParcInformatique`.

**Contrepartie.** L'approche objet demande une conception préalable et ajoute un léger coût (vtable, indirection), négligeable ici devant le parcours du parc.

## Compilation

    g++ -std=c++17 -Wall -Wextra -Wpedantic *.cpp -o gestion_parc
    ./gestion_parc

ou `make`, puis `./gestion_parc`.
