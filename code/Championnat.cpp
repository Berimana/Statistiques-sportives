#include "Championnat.h"
#include <utility>

Championnat::Championnat(const std::string& nom, const std::string& saison)
    : nom(nom), saison(saison), personnes(), equipes(), matchs()
{
}

// --- Accesseurs ---
const std::string& Championnat::getNom() const { return nom; }
const std::string& Championnat::getSaison() const { return saison; }
const std::vector<std::unique_ptr<Equipe>>& Championnat::getEquipes() const { return equipes; }
const std::vector<Match>& Championnat::getMatchs() const { return matchs; }

// --- Création ---
Equipe* Championnat::creerEquipe(const std::string& nom, const std::string& ville) {
    equipes.push_back(std::make_unique<Equipe>(nom, ville));
    return equipes.back().get();   // pointeur NON propriétaire rendu à l'appelant
}

Joueur* Championnat::creerJoueur(Equipe& equipe, const std::string& nom, const std::string& prenom,
                                 int age, int numero, Poste poste, int taille) {
    auto joueur = std::make_unique<Joueur>(nom, prenom, age, numero, poste, taille);
    Joueur* ptr = joueur.get();
    equipe.ajouterJoueur(ptr);                // peut lever une exception : unique_ptr libère alors le joueur
    personnes.push_back(std::move(joueur));   // le championnat en devient propriétaire
    return ptr;
}

Entraineur* Championnat::creerEntraineur(Equipe& equipe, const std::string& nom,
                                         const std::string& prenom, int age, int anneesExperience) {
    auto entraineur = std::make_unique<Entraineur>(nom, prenom, age, anneesExperience);
    Entraineur* ptr = entraineur.get();
    equipe.setEntraineur(ptr);
    personnes.push_back(std::move(entraineur));
    return ptr;
}

void Championnat::ajouterMatch(Match m) {
    matchs.push_back(std::move(m));
}

// --- Fichiers ---
void Championnat::chargerDonnees(const std::string& /*dossier*/) {
    // TODO Phase 2 : lire dossier/equipes.txt, entraineurs.txt, joueurs.txt, matchs.txt
    //                (std::ifstream, std::getline, découpage sur ';')
}

void Championnat::sauvegarderClassement(const std::string& /*fichier*/) const {
    // TODO Phase 2 : écrire classement() dans un fichier texte (std::ofstream)
}

// --- Statistiques ---
std::vector<Equipe*> Championnat::classement() const {
    // TODO Phase 2 : copier les pointeurs puis std::sort, meilleure équipe en tête :
    //                comparateur [](Equipe* a, Equipe* b) { return *b < *a; }  (Equipe::operator<)
    return {};
}

std::vector<Joueur*> Championnat::meilleursMarqueurs(std::size_t /*n*/) const {
    // TODO Phase 2 : filtrer les Joueur parmi personnes, trier avec *b < *a (Joueur::operator<),
    //                garder les n premiers
    return {};
}

// --- Affichage polymorphe ---
void Championnat::afficherPersonnes(std::ostream& os) const {
    // Chaque élément est vu comme une Personne& : afficher() appelle
    // automatiquement la version de Joueur ou d'Entraineur (liaison dynamique).
    for (const auto& p : personnes) os << "  " << *p << "\n";
}
