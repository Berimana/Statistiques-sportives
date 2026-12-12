#ifndef MATCH_H
#define MATCH_H

#include "PerformanceMatch.h"   // inclusion complète : Match CONTIENT des PerformanceMatch
#include <iostream>
#include <string>
#include <vector>

class Equipe;   // déclaration anticipée : Match ne stocke que des pointeurs vers Equipe

class Match {
public:
    Match(Equipe* domicile, Equipe* exterieur, const std::string& date);   // date "AAAA-MM-JJ"

    // --- Accesseurs ---
    Equipe* getDomicile() const;
    Equipe* getExterieur() const;
    const std::string& getDate() const;
    int getScoreDomicile() const;
    int getScoreExterieur() const;
    bool getJoue() const;
    const std::vector<PerformanceMatch>& getPerformances() const;

    // --- Déroulement du match ---
    void ajouterPerformance(const PerformanceMatch& p);
    void enregistrerResultat(int scoreDom, int scoreExt);   // Phase 2
    Equipe* getVainqueur() const;                           // Phase 2
    const PerformanceMatch* meilleurePerformance() const;   // Phase 2 (MVP du match)

    bool operator<(const Match& autre) const;   // ordre chronologique

    friend std::ostream& operator<<(std::ostream& os, const Match& m);

private:
    Equipe* domicile;     // association "oppose" --> 2 Equipe : les équipes existent sans le match
    Equipe* exterieur;
    std::string date;
    int scoreDomicile;
    int scoreExterieur;
    bool joue;
    std::vector<PerformanceMatch> performances;   // composition "feuille de stats"
};

#endif
