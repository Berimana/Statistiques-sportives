#ifndef CHAMPIONNAT_H
#define CHAMPIONNAT_H

#include "Entraineur.h"
#include "Equipe.h"
#include "Joueur.h"
#include "Match.h"
#include "Personne.h"
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// Classe centrale : POSSÈDE toutes les personnes, équipes et matchs (compositions "possède")
// et fournit les traitements : fichiers, classement, meilleurs marqueurs.
class Championnat {
public:
    Championnat(const std::string& nom, const std::string& saison);

    // Non copiable : il possède ses objets via des unique_ptr
    Championnat(const Championnat&) = delete;
    Championnat& operator=(const Championnat&) = delete;

    // --- Accesseurs (lecture seule) ---
    const std::string& getNom() const;
    const std::string& getSaison() const;
    const std::vector<std::unique_ptr<Equipe>>& getEquipes() const;
    const std::vector<Match>& getMatchs() const;

    // --- Création des objets (le championnat en devient propriétaire) ---
    Equipe* creerEquipe(const std::string& nom, const std::string& ville);
    Joueur* creerJoueur(Equipe& equipe, const std::string& nom, const std::string& prenom,
                        int age, int numero, Poste poste, int taille = 200);
    Entraineur* creerEntraineur(Equipe& equipe, const std::string& nom, const std::string& prenom,
                                int age, int anneesExperience = 0);
    void ajouterMatch(Match m);   // par valeur puis déplacé dans le vecteur

    // --- Fichiers ---
    void chargerDonnees(const std::string& dossier);               // Phase 2
    void sauvegarderClassement(const std::string& fichier) const;  // Phase 2

    // --- Statistiques ---
    std::vector<Equipe*> classement() const;                       // Phase 2 (std::sort)
    std::vector<Joueur*> meilleursMarqueurs(std::size_t n) const;  // Phase 2 (std::sort)

    // --- Affichage polymorphe ---
    void afficherPersonnes(std::ostream& os) const;

private:
    std::string nom;
    std::string saison;
    std::vector<std::unique_ptr<Personne>> personnes;   // joueurs ET entraîneurs (polymorphe)
    std::vector<std::unique_ptr<Equipe>> equipes;
    std::vector<Match> matchs;
};

#endif
