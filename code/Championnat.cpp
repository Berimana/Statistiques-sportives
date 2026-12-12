#include "Championnat.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

// --- Outils de lecture de fichiers (fonctions internes à ce fichier) ---
namespace {

std::vector<std::string> decouper(const std::string& ligne, char separateur) {
    std::vector<std::string> champs;
    std::stringstream flux(ligne);
    std::string champ;
    while (std::getline(flux, champ, separateur)) champs.push_back(champ);
    return champs;
}

bool estUtile(const std::string& ligne) {
    return !ligne.empty() && ligne[0] != '#';   // ignore lignes vides et commentaires
}

void verifierNbChamps(const std::vector<std::string>& champs, std::size_t attendu) {
    if (champs.size() != attendu) {
        throw std::invalid_argument(std::to_string(attendu) + " champs attendus, "
                                    + std::to_string(champs.size()) + " trouves");
    }
}

std::ifstream ouvrir(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier) throw std::runtime_error("Impossible d'ouvrir " + chemin);
    return fichier;
}

}  // namespace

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
    for (const auto& e : equipes) {
        if (e->getNom() == nom) throw std::invalid_argument("Equipe deja existante : " + nom);
    }
    equipes.push_back(std::make_unique<Equipe>(nom, ville));
    return equipes.back().get();   // pointeur NON propriétaire rendu à l'appelant
}

Joueur* Championnat::creerJoueur(Equipe& equipe, const std::string& nom, const std::string& prenom,
                                 int age, int numero, Poste poste, int taille) {
    // Vérifié AVANT la création : un joueur refusé ne doit pas consommer d'identifiant
    if (equipe.trouverJoueur(numero) != nullptr) {
        throw std::invalid_argument("Numero " + std::to_string(numero) + " deja pris dans "
                                    + equipe.getNom());
    }
    auto joueur = std::make_unique<Joueur>(nom, prenom, age, numero, poste, taille);
    Joueur* ptr = joueur.get();
    equipe.ajouterJoueur(ptr);                // peut encore lever (effectif plein) : unique_ptr libère alors le joueur
    personnes.push_back(std::move(joueur));   // le championnat en devient propriétaire
    return ptr;
}

Entraineur* Championnat::creerEntraineur(Equipe& equipe, const std::string& nom,
                                         const std::string& prenom, int age, int anneesExperience) {
    if (equipe.getEntraineur() != nullptr) {
        throw std::invalid_argument(equipe.getNom() + " a deja un entraineur");
    }
    auto entraineur = std::make_unique<Entraineur>(nom, prenom, age, anneesExperience);
    Entraineur* ptr = entraineur.get();
    equipe.setEntraineur(ptr);
    personnes.push_back(std::move(entraineur));
    return ptr;
}

void Championnat::ajouterMatch(Match m) {
    matchs.push_back(std::move(m));   // m est une copie locale : on peut la déplacer
}

// --- Fichiers ---
void Championnat::chargerDonnees(const std::string& dossier) {
    // Recherche d'une équipe par son nom (utilisée par les trois derniers fichiers)
    auto equipeNommee = [this](const std::string& nomEquipe) -> Equipe* {
        for (const auto& e : equipes) {
            if (e->getNom() == nomEquipe) return e.get();
        }
        throw std::invalid_argument("Equipe inconnue : " + nomEquipe);
    };

    // Lit un fichier ligne par ligne ; toute erreur est signalée avec le fichier et la ligne
    auto lireFichier = [](const std::string& chemin, auto traiterLigne) {
        std::ifstream fichier = ouvrir(chemin);
        std::string ligne;
        int numeroLigne = 0;
        while (std::getline(fichier, ligne)) {
            ++numeroLigne;
            if (!estUtile(ligne)) continue;
            try {
                traiterLigne(decouper(ligne, ';'));
            } catch (const std::exception& e) {
                throw std::runtime_error(chemin + " ligne " + std::to_string(numeroLigne)
                                         + " : " + e.what());
            }
        }
    };

    lireFichier(dossier + "/equipes.txt", [&](const std::vector<std::string>& c) {
        verifierNbChamps(c, 2);
        creerEquipe(c[0], c[1]);
    });

    lireFichier(dossier + "/entraineurs.txt", [&](const std::vector<std::string>& c) {
        verifierNbChamps(c, 5);
        creerEntraineur(*equipeNommee(c[0]), c[1], c[2], std::stoi(c[3]), std::stoi(c[4]));
    });

    lireFichier(dossier + "/joueurs.txt", [&](const std::vector<std::string>& c) {
        verifierNbChamps(c, 7);
        creerJoueur(*equipeNommee(c[0]), c[1], c[2], std::stoi(c[3]), std::stoi(c[4]),
                    texteVersPoste(c[5]), std::stoi(c[6]));
    });

    // matchs.txt : une ligne MATCH suivie de ses lignes PERF
    std::unique_ptr<Match> enCours;
    int scoreDom = 0, scoreExt = 0;
    auto terminerMatch = [&]() {
        if (!enCours) return;
        enCours->enregistrerResultat(scoreDom, scoreExt);   // met à jour équipes, entraîneurs, joueurs
        ajouterMatch(std::move(*enCours));
        enCours.reset();
    };

    lireFichier(dossier + "/matchs.txt", [&](const std::vector<std::string>& c) {
        if (!c.empty() && c[0] == "MATCH") {
            verifierNbChamps(c, 6);
            terminerMatch();
            enCours = std::make_unique<Match>(equipeNommee(c[2]), equipeNommee(c[3]), c[1]);
            scoreDom = std::stoi(c[4]);
            scoreExt = std::stoi(c[5]);
        } else if (!c.empty() && c[0] == "PERF") {
            verifierNbChamps(c, 7);
            if (!enCours) throw std::invalid_argument("ligne PERF avant toute ligne MATCH");
            Joueur* j = equipeNommee(c[1])->trouverJoueur(std::stoi(c[2]));
            if (j == nullptr) throw std::invalid_argument("joueur #" + c[2] + " introuvable dans " + c[1]);
            enCours->ajouterPerformance(PerformanceMatch(j, std::stoi(c[3]), std::stoi(c[4]),
                                                         std::stoi(c[5]), std::stoi(c[6])));
        } else {
            throw std::invalid_argument("type de ligne inconnu (MATCH ou PERF attendu)");
        }
    });
    terminerMatch();   // le dernier match du fichier
}

void Championnat::sauvegarderClassement(const std::string& fichier) const {
    std::ofstream sortie(fichier);
    if (!sortie) throw std::runtime_error("Impossible d'ecrire dans " + fichier);

    sortie << "# Classement " << nom << " " << saison << "\n";
    sortie << "# rang;equipe;victoires;defaites;pourcentage;differentiel\n";
    int rang = 1;
    for (const Equipe* e : classement()) {
        sortie << rang++ << ";" << e->getNom() << ";" << e->getVictoires() << ";"
               << e->getDefaites() << ";" << std::fixed << std::setprecision(1)
               << e->pourcentageVictoires() << ";" << e->differentiel() << "\n";
    }
}

// --- Statistiques ---
std::vector<Equipe*> Championnat::classement() const {
    std::vector<Equipe*> resultat;
    for (const auto& e : equipes) resultat.push_back(e.get());
    // Meilleure équipe en tête : on inverse les arguments de Equipe::operator<
    std::stable_sort(resultat.begin(), resultat.end(),
                     [](const Equipe* a, const Equipe* b) { return *b < *a; });
    return resultat;
}

std::vector<Joueur*> Championnat::meilleursMarqueurs(std::size_t n) const {
    std::vector<Joueur*> joueurs;
    for (const auto& p : personnes) {
        // dynamic_cast : renvoie nullptr si la Personne n'est pas un Joueur (ex. un Entraineur)
        if (Joueur* j = dynamic_cast<Joueur*>(p.get())) joueurs.push_back(j);
    }
    std::stable_sort(joueurs.begin(), joueurs.end(),
                     [](const Joueur* a, const Joueur* b) { return *b < *a; });   // Joueur::operator<
    if (joueurs.size() > n) joueurs.resize(n);
    return joueurs;
}

// --- Affichage polymorphe ---
void Championnat::afficherPersonnes(std::ostream& os) const {
    // Chaque élément est vu comme une Personne& : afficher() appelle
    // automatiquement la version de Joueur ou d'Entraineur (liaison dynamique).
    for (const auto& p : personnes) os << "  " << *p << "\n";
}
