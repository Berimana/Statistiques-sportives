#ifndef PERFORMANCEMATCH_H
#define PERFORMANCEMATCH_H

#include <iostream>

class Joueur;   // déclaration anticipée : on ne stocke qu'un pointeur

// La ligne de statistiques d'UN joueur dans UN match (la "box score").
// Elle appartient au Match (composition). Une fois créée, elle ne change plus :
// c'est le relevé d'un match joué, d'où l'absence de mutateurs.
class PerformanceMatch {
public:
    // Deux constructeurs (exigence E4)
    explicit PerformanceMatch(Joueur* joueur);   // ligne vide : le joueur n'a pas joué
    PerformanceMatch(Joueur* joueur, int minutes, int points, int rebonds, int passes);

    // --- Accesseurs ---
    Joueur* getJoueur() const;
    int getMinutes() const;
    int getPoints() const;
    int getRebonds() const;
    int getPasses() const;

    int evaluation() const;   // points + rebonds + passes

    bool operator<(const PerformanceMatch& autre) const;   // compare l'évaluation

    friend std::ostream& operator<<(std::ostream& os, const PerformanceMatch& p);

private:
    Joueur* joueur;   // association --> "1" Joueur : le joueur existe en dehors du match
    int minutes;
    int points;
    int rebonds;
    int passes;
};

#endif
