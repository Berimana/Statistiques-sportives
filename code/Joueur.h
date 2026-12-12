#ifndef JOUEUR_H
#define JOUEUR_H

#include "Personne.h"
#include <string>

class PerformanceMatch;   // déclaration anticipée : une référence suffit ici

// «enumeration» Poste : association Joueur --> "1" Poste
enum class Poste { Meneur, Arriere, Ailier, AilierFort, Pivot };

// Fonctions libres liées à l'énumération (une énumération n'a pas de méthodes en UML)
std::string posteVersTexte(Poste poste);
Poste texteVersPoste(const std::string& texte);

// Héritage : un joueur EST une personne.
class Joueur : public Personne {
public:
    // Valeurs par défaut pour le poste et la taille (exigence E4)
    Joueur(const std::string& nom, const std::string& prenom, int age,
           int numero, Poste poste = Poste::Ailier, int taille = 200);

    // --- Accesseurs ---
    int getNumero() const;
    Poste getPoste() const;
    int getTaille() const;
    int getMatchsJoues() const;
    int getTotalPoints() const;
    int getTotalRebonds() const;
    int getTotalPasses() const;

    // --- Mutateurs contrôlés ---
    void setNumero(int numero);          // 0 à 99
    void setPoste(Poste poste);
    void setTaille(int taille);          // 150 à 240 cm

    std::string getNomMaillot() const;   // nom imprimé sur le maillot, ex. "DIALLO"

    // --- Statistiques ---
    void ajouterPerformance(const PerformanceMatch& perf);   // Phase 2
    double moyennePoints() const;
    double evaluation() const;                                // Phase 2

    // --- Redéfinitions (polymorphisme) ---
    std::string getRole() const override;
    void afficher(std::ostream& os) const override;

    // --- Opérateurs de comparaison ---
    bool operator==(const Joueur& autre) const;   // même identifiant
    bool operator<(const Joueur& autre) const;    // moins de points par match

private:
    int numero;
    Poste poste;
    int taille;          // en cm
    int matchsJoues;
    int totalPoints;
    int totalRebonds;
    int totalPasses;
};

#endif
