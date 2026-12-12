#ifndef ENTRAINEUR_H
#define ENTRAINEUR_H

#include "Personne.h"
#include <string>

// Héritage : un entraîneur EST une personne.
class Entraineur : public Personne {
public:
    Entraineur(const std::string& nom, const std::string& prenom, int age,
               int anneesExperience = 0);

    // --- Accesseurs ---
    int getAnneesExperience() const;
    int getVictoires() const;
    int getDefaites() const;

    // --- Mutateur contrôlé ---
    void setAnneesExperience(int annees);   // 0 à 60

    // --- Bilan ---
    void enregistrerResultat(bool victoire);   // Phase 2
    double pourcentageVictoires() const;

    // --- Redéfinitions (polymorphisme) ---
    std::string getRole() const override;
    void afficher(std::ostream& os) const override;

private:
    int anneesExperience;
    int victoires;
    int defaites;
};

#endif
