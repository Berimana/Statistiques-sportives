#include "Entraineur.h"

Entraineur::Entraineur(const std::string& nom, const std::string& prenom, int age,
                       int anneesExperience)
    : Personne(nom, prenom, age),
      anneesExperience(verifierIntervalle(anneesExperience, 0, 60, "anneesExperience")),
      victoires(0),
      defaites(0)
{
}

int Entraineur::getAnneesExperience() const { return anneesExperience; }
int Entraineur::getVictoires() const { return victoires; }
int Entraineur::getDefaites() const { return defaites; }

void Entraineur::setAnneesExperience(int annees) {
    anneesExperience = verifierIntervalle(annees, 0, 60, "anneesExperience");
}

void Entraineur::enregistrerResultat(bool victoire) {
    if (victoire) ++victoires;
    else          ++defaites;
}

double Entraineur::pourcentageVictoires() const {
    int total = victoires + defaites;
    return total == 0 ? 0.0 : 100.0 * victoires / total;
}

std::string Entraineur::getRole() const { return "Entraineur"; }

void Entraineur::afficher(std::ostream& os) const {
    Personne::afficher(os);
    os << " | " << anneesExperience << " ans d'experience, bilan "
       << victoires << "V-" << defaites << "D";
}
