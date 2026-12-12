#include "Match.h"
#include "Equipe.h"
#include "Entraineur.h"
#include "Joueur.h"
#include <algorithm>
#include <stdexcept>

Match::Match(Equipe* domicile, Equipe* exterieur, const std::string& date)
    : domicile(domicile),
      exterieur(exterieur),
      date(date),
      scoreDomicile(0),
      scoreExterieur(0),
      joue(false),
      performances()
{
    if (domicile == nullptr || exterieur == nullptr) {
        throw std::invalid_argument("Match : equipe nulle");
    }
    if (*domicile == *exterieur) {   // Equipe::operator== (même nom)
        throw std::invalid_argument("Match : une equipe ne peut pas jouer contre elle-meme");
    }
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        throw std::invalid_argument("Match : date attendue au format AAAA-MM-JJ : " + date);
    }
}

// --- Accesseurs ---
Equipe* Match::getDomicile() const { return domicile; }
Equipe* Match::getExterieur() const { return exterieur; }
const std::string& Match::getDate() const { return date; }
int Match::getScoreDomicile() const { return scoreDomicile; }
int Match::getScoreExterieur() const { return scoreExterieur; }
bool Match::getJoue() const { return joue; }
const std::vector<PerformanceMatch>& Match::getPerformances() const { return performances; }

// --- Déroulement ---
void Match::ajouterPerformance(const PerformanceMatch& p) {
    if (joue) throw std::logic_error("Match deja enregistre : feuille de stats fermee");
    const Joueur* j = p.getJoueur();
    bool chezDomicile  = domicile->trouverJoueur(j->getNumero()) == j;
    bool chezExterieur = exterieur->trouverJoueur(j->getNumero()) == j;
    if (!chezDomicile && !chezExterieur) {
        throw std::invalid_argument(j->getNomComplet() + " ne joue dans aucune des deux equipes");
    }
    performances.push_back(p);   // copie : le match possède ses propres lignes de stats
}

void Match::enregistrerResultat(int scoreDom, int scoreExt) {
    if (joue) throw std::logic_error("Match du " + date + " deja enregistre");
    if (scoreDom < 0 || scoreExt < 0) throw std::invalid_argument("Score negatif");
    if (scoreDom == scoreExt) throw std::invalid_argument("Pas de match nul au basketball");

    // Cohérence : les points de la feuille de stats doivent égaler le score de chaque équipe
    if (!performances.empty()) {
        int totalDom = 0, totalExt = 0;
        for (const PerformanceMatch& p : performances) {
            const Joueur* j = p.getJoueur();
            if (domicile->trouverJoueur(j->getNumero()) == j) totalDom += p.getPoints();
            else                                              totalExt += p.getPoints();
        }
        if (totalDom != scoreDom || totalExt != scoreExt) {
            throw std::invalid_argument("Feuille de stats incoherente le " + date + " : "
                + std::to_string(totalDom) + "-" + std::to_string(totalExt) + " au lieu de "
                + std::to_string(scoreDom) + "-" + std::to_string(scoreExt));
        }
    }

    scoreDomicile = scoreDom;
    scoreExterieur = scoreExt;
    joue = true;

    // Mise à jour de tous les objets associés
    domicile->enregistrerResultat(scoreDom, scoreExt);
    exterieur->enregistrerResultat(scoreExt, scoreDom);
    if (domicile->getEntraineur())  domicile->getEntraineur()->enregistrerResultat(scoreDom > scoreExt);
    if (exterieur->getEntraineur()) exterieur->getEntraineur()->enregistrerResultat(scoreExt > scoreDom);
    for (const PerformanceMatch& p : performances) {
        p.getJoueur()->ajouterPerformance(p);
    }
}

Equipe* Match::getVainqueur() const {
    if (!joue) return nullptr;
    return scoreDomicile > scoreExterieur ? domicile : exterieur;
}

const PerformanceMatch* Match::meilleurePerformance() const {
    if (performances.empty()) return nullptr;
    // std::max_element utilise PerformanceMatch::operator<
    return &*std::max_element(performances.begin(), performances.end());
}

// Le format ISO AAAA-MM-JJ se trie correctement comme une simple chaîne
bool Match::operator<(const Match& autre) const { return date < autre.date; }

// --- Affichage ---
std::ostream& operator<<(std::ostream& os, const Match& m) {
    os << m.date << " | " << m.domicile->getNom() << " vs " << m.exterieur->getNom() << " | ";
    if (m.joue) os << m.scoreDomicile << " - " << m.scoreExterieur;
    else        os << "a jouer";
    for (const PerformanceMatch& p : m.performances) {
        os << "\n   " << p;
    }
    return os;
}
