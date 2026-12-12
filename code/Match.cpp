#include "Match.h"
#include "Equipe.h"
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
    if (domicile == exterieur) {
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
    performances.push_back(p);   // copie : le match possède ses propres lignes de stats
}

void Match::enregistrerResultat(int /*scoreDom*/, int /*scoreExt*/) {
    // TODO Phase 2 : refuser une égalité (pas de match nul au basket), enregistrer les scores,
    //                mettre joue à true, puis mettre à jour les deux Equipe, leurs Entraineur
    //                et chaque Joueur via ses PerformanceMatch.
}

Equipe* Match::getVainqueur() const {
    // TODO Phase 2 : nullptr si le match n'est pas joué, sinon l'équipe au plus grand score
    return nullptr;
}

const PerformanceMatch* Match::meilleurePerformance() const {
    // TODO Phase 2 : std::max_element sur performances (utilise PerformanceMatch::operator<)
    return nullptr;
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
