#include "PerformanceMatch.h"
#include "Joueur.h"
#include <stdexcept>

PerformanceMatch::PerformanceMatch(Joueur* joueur)
    : PerformanceMatch(joueur, 0, 0, 0, 0)   // constructeur délégué
{
}

PerformanceMatch::PerformanceMatch(Joueur* joueur, int minutes, int points, int rebonds, int passes)
    : joueur(joueur),
      minutes(minutes),
      points(points),
      rebonds(rebonds),
      passes(passes)
{
    if (joueur == nullptr) {
        throw std::invalid_argument("PerformanceMatch : joueur nul");
    }
    // Valeurs positives et réalistes pour un match de 40 min (+ prolongations)
    if (minutes < 0 || minutes > 60 || points < 0 || points > 100
        || rebonds < 0 || rebonds > 50 || passes < 0 || passes > 40) {
        throw std::invalid_argument("PerformanceMatch : statistiques invalides pour "
                                    + joueur->getNomComplet());
    }
}

Joueur* PerformanceMatch::getJoueur() const { return joueur; }
int PerformanceMatch::getMinutes() const { return minutes; }
int PerformanceMatch::getPoints() const { return points; }
int PerformanceMatch::getRebonds() const { return rebonds; }
int PerformanceMatch::getPasses() const { return passes; }

int PerformanceMatch::evaluation() const { return points + rebonds + passes; }

bool PerformanceMatch::operator<(const PerformanceMatch& autre) const {
    return evaluation() < autre.evaluation();
}

std::ostream& operator<<(std::ostream& os, const PerformanceMatch& p) {
    os << p.joueur->getNomMaillot() << " (#" << p.joueur->getNumero() << ") : "
       << p.minutes << " min, " << p.points << " pts, " << p.rebonds << " reb, "
       << p.passes << " pd (eval " << p.evaluation() << ")";
    return os;
}
