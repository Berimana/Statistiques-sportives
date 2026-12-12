#include "Joueur.h"
#include "PerformanceMatch.h"
#include <cctype>
#include <iomanip>
#include <stdexcept>

// --- Fonctions libres de l'énumération Poste ---
std::string posteVersTexte(Poste poste) {
    switch (poste) {
        case Poste::Meneur:     return "Meneur";
        case Poste::Arriere:    return "Arriere";
        case Poste::Ailier:     return "Ailier";
        case Poste::AilierFort: return "AilierFort";
        case Poste::Pivot:      return "Pivot";
    }
    return "Inconnu";
}

Poste texteVersPoste(const std::string& texte) {
    if (texte == "Meneur")     return Poste::Meneur;
    if (texte == "Arriere")    return Poste::Arriere;
    if (texte == "Ailier")     return Poste::Ailier;
    if (texte == "AilierFort") return Poste::AilierFort;
    if (texte == "Pivot")      return Poste::Pivot;
    throw std::invalid_argument("Poste inconnu : " + texte);
}

// --- Joueur ---
Joueur::Joueur(const std::string& nom, const std::string& prenom, int age,
               int numero, Poste poste, int taille)
    : Personne(nom, prenom, age),                        // construit d'abord la partie "Personne"
      numero(verifierIntervalle(numero, 0, 99, "numero")),
      poste(poste),
      taille(verifierIntervalle(taille, 150, 240, "taille")),
      matchsJoues(0),
      totalPoints(0),
      totalRebonds(0),
      totalPasses(0)
{
}

// --- Accesseurs ---
int Joueur::getNumero() const { return numero; }
Poste Joueur::getPoste() const { return poste; }
int Joueur::getTaille() const { return taille; }
int Joueur::getMatchsJoues() const { return matchsJoues; }
int Joueur::getTotalPoints() const { return totalPoints; }
int Joueur::getTotalRebonds() const { return totalRebonds; }
int Joueur::getTotalPasses() const { return totalPasses; }

// --- Mutateurs ---
void Joueur::setNumero(int numero) { this->numero = verifierIntervalle(numero, 0, 99, "numero"); }
void Joueur::setPoste(Poste poste) { this->poste = poste; }
void Joueur::setTaille(int taille) { this->taille = verifierIntervalle(taille, 150, 240, "taille"); }

std::string Joueur::getNomMaillot() const {
    std::string maillot = nom;   // accès direct à l'attribut protected hérité
    for (char& c : maillot) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return maillot;
}

// --- Statistiques ---
void Joueur::ajouterPerformance(const PerformanceMatch& perf) {
    if (perf.getJoueur() != this) {
        throw std::invalid_argument("ajouterPerformance : cette ligne concerne un autre joueur");
    }
    if (perf.getMinutes() == 0) return;   // resté sur le banc : le match ne compte pas
    ++matchsJoues;
    totalPoints  += perf.getPoints();
    totalRebonds += perf.getRebonds();
    totalPasses  += perf.getPasses();
}

double Joueur::moyennePoints() const {
    return matchsJoues == 0 ? 0.0 : static_cast<double>(totalPoints) / matchsJoues;
}

double Joueur::evaluation() const {
    // Évaluation moyenne par match : (points + rebonds + passes) / matchs joués
    if (matchsJoues == 0) return 0.0;
    return static_cast<double>(totalPoints + totalRebonds + totalPasses) / matchsJoues;
}

// --- Polymorphisme ---
std::string Joueur::getRole() const { return "Joueur"; }

void Joueur::afficher(std::ostream& os) const {
    Personne::afficher(os);   // réutilise l'affichage de la classe mère...
    os << " | #" << numero << " " << posteVersTexte(poste) << ", " << taille << " cm"   // ...et le complète
       << " | " << matchsJoues << " match(s), "
       << std::fixed << std::setprecision(1) << moyennePoints() << " pts/match";
}

// --- Opérateurs ---
bool Joueur::operator==(const Joueur& autre) const { return getId() == autre.getId(); }
bool Joueur::operator<(const Joueur& autre) const { return moyennePoints() < autre.moyennePoints(); }
