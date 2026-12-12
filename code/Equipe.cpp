#include "Equipe.h"
#include "Entraineur.h"
#include "Joueur.h"
#include <algorithm>
#include <stdexcept>

Equipe::Equipe(const std::string& nom, const std::string& ville)
    : nom(nom),
      ville(ville),
      entraineur(nullptr),
      joueurs(),
      victoires(0),
      defaites(0),
      pointsMarques(0),
      pointsEncaisses(0)
{
    if (nom.empty()) throw std::invalid_argument("Une equipe doit avoir un nom");
}

// --- Accesseurs ---
const std::string& Equipe::getNom() const { return nom; }
const std::string& Equipe::getVille() const { return ville; }
Entraineur* Equipe::getEntraineur() const { return entraineur; }
const std::vector<Joueur*>& Equipe::getJoueurs() const { return joueurs; }
int Equipe::getVictoires() const { return victoires; }
int Equipe::getDefaites() const { return defaites; }
int Equipe::getPointsMarques() const { return pointsMarques; }
int Equipe::getPointsEncaisses() const { return pointsEncaisses; }

// --- Mutateur ---
void Equipe::setEntraineur(Entraineur* entraineur) { this->entraineur = entraineur; }

// --- Effectif ---
void Equipe::ajouterJoueur(Joueur* j) {
    if (j == nullptr) throw std::invalid_argument("ajouterJoueur : joueur nul");
    if (joueurs.size() >= EFFECTIF_MAX) throw std::length_error("Effectif complet : " + nom);
    for (const Joueur* existant : joueurs) {
        if (existant->getNumero() == j->getNumero()) {
            throw std::invalid_argument("Numero " + std::to_string(j->getNumero())
                                        + " deja pris dans " + nom);
        }
    }
    joueurs.push_back(j);
}

void Equipe::retirerJoueur(int numero) {
    auto it = std::find_if(joueurs.begin(), joueurs.end(),
                           [numero](const Joueur* j) { return j->getNumero() == numero; });
    if (it == joueurs.end()) {
        throw std::invalid_argument("Aucun joueur #" + std::to_string(numero) + " dans " + nom);
    }
    joueurs.erase(it);   // agrégation : on retire le lien, le joueur continue d'exister
}

Joueur* Equipe::trouverJoueur(int numero) const {
    for (Joueur* j : joueurs) {
        if (j->getNumero() == numero) return j;
    }
    return nullptr;   // nullptr = "pas trouvé", à tester par l'appelant
}

// --- Résultats ---
void Equipe::enregistrerResultat(int marques, int encaisses) {
    if (marques < 0 || encaisses < 0) throw std::invalid_argument("Score negatif pour " + nom);
    if (marques == encaisses) throw std::invalid_argument("Pas de match nul au basketball");
    if (marques > encaisses) ++victoires;
    else                     ++defaites;
    pointsMarques   += marques;
    pointsEncaisses += encaisses;
}

double Equipe::pourcentageVictoires() const {
    int nbMatchs = victoires + defaites;
    return nbMatchs == 0 ? 0.0 : 100.0 * victoires / nbMatchs;
}

int Equipe::differentiel() const { return pointsMarques - pointsEncaisses; }

// --- Comparaisons ---
bool Equipe::operator==(const Equipe& autre) const { return nom == autre.nom; }

bool Equipe::operator<(const Equipe& autre) const {
    // Critère 1 : pourcentage de victoires ; critère 2 : différentiel de points
    if (pourcentageVictoires() != autre.pourcentageVictoires()) {
        return pourcentageVictoires() < autre.pourcentageVictoires();
    }
    return differentiel() < autre.differentiel();
}

// --- Affichage ---
std::ostream& operator<<(std::ostream& os, const Equipe& e) {
    os << e.nom << " (" << e.ville << ") - " << e.victoires << "V-" << e.defaites << "D\n";
    os << "   Entraineur : " << (e.entraineur ? e.entraineur->getNomComplet() : "aucun") << "\n";
    os << "   Effectif (" << e.joueurs.size() << "/" << Equipe::EFFECTIF_MAX << ") :";
    for (const Joueur* j : e.joueurs) {
        os << " #" << j->getNumero() << " " << j->getNomMaillot()
           << " (" << posteVersTexte(j->getPoste()) << ")";
    }
    return os;
}
