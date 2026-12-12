#ifndef EQUIPE_H
#define EQUIPE_H

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

class Joueur;       // déclarations anticipées : Equipe ne manipule que des pointeurs
class Entraineur;

class Equipe {
public:
    static constexpr std::size_t EFFECTIF_MAX = 15;   // constante de classe partagée

    Equipe(const std::string& nom, const std::string& ville);

    // --- Accesseurs ---
    const std::string& getNom() const;
    const std::string& getVille() const;
    Entraineur* getEntraineur() const;
    const std::vector<Joueur*>& getJoueurs() const;   // référence const : ni copie ni modification
    int getVictoires() const;
    int getDefaites() const;
    int getPointsMarques() const;
    int getPointsEncaisses() const;

    // --- Mutateur : association "dirigée par" (0..1) ---
    void setEntraineur(Entraineur* entraineur);

    // --- Gestion de l'effectif : agrégation "effectif" (0..15) ---
    void ajouterJoueur(Joueur* j);                // refuse : nul, effectif plein, numéro déjà pris
    void retirerJoueur(int numero);               // Phase 2
    Joueur* trouverJoueur(int numero) const;      // Phase 2

    // --- Résultats ---
    void enregistrerResultat(int marques, int encaisses);   // Phase 2
    double pourcentageVictoires() const;
    int differentiel() const;                     // points marqués - points encaissés

    // --- Comparaisons ---
    bool operator==(const Equipe& autre) const;   // même nom
    bool operator<(const Equipe& autre) const;    // *this est moins bien classée que autre

    friend std::ostream& operator<<(std::ostream& os, const Equipe& e);

private:
    std::string nom;
    std::string ville;
    Entraineur* entraineur;          // association 0..1 (non possédé)
    std::vector<Joueur*> joueurs;    // agrégation 0..15 (non possédés)
    int victoires;
    int defaites;
    int pointsMarques;
    int pointsEncaisses;
};

#endif
