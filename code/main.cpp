// Phase 1 : crée quelques objets et affiche leurs attributs.
#include "Championnat.h"
#include <iostream>
#include <stdexcept>

int main() {
    Championnat ligue("Ligue Universitaire de Basket", "2026-2027");

    // --- Équipes ---
    Equipe* paris = ligue.creerEquipe("Lions de Paris", "Paris");
    Equipe* lyon  = ligue.creerEquipe("Aigles de Lyon", "Lyon");

    // --- Entraîneurs ---
    ligue.creerEntraineur(*paris, "Lefevre", "Bernard", 52, 18);
    ligue.creerEntraineur(*lyon, "Moreau", "Claire", 45);          // expérience par défaut : 0

    // --- Joueurs ---
    Joueur* diallo = ligue.creerJoueur(*paris, "Diallo", "Moussa", 24, 7, Poste::Meneur, 188);
    ligue.creerJoueur(*paris, "Kone", "Yannick", 31, 12, Poste::Pivot, 213);
    Joueur* okafor = ligue.creerJoueur(*lyon, "Okafor", "Samuel", 30, 33, Poste::Pivot, 216);
    ligue.creerJoueur(*lyon, "Bernard", "Lucas", 26, 3, Poste::Meneur);   // taille par défaut : 200

    std::cout << "=== " << ligue.getNom() << " (" << ligue.getSaison() << ") ===\n\n";

    std::cout << "--- Equipes ---\n";
    for (const auto& e : ligue.getEquipes()) std::cout << *e << "\n";

    std::cout << "\n--- Personnes (affichage polymorphe via Personne&) ---\n";
    ligue.afficherPersonnes(std::cout);

    std::cout << "\n--- Un match et sa feuille de stats ---\n";
    Match m(paris, lyon, "2026-10-03");
    m.ajouterPerformance(PerformanceMatch(diallo, 34, 18, 3, 9));
    m.ajouterPerformance(PerformanceMatch(okafor, 32, 24, 13, 2));
    ligue.ajouterMatch(m);
    for (const Match& match : ligue.getMatchs()) std::cout << match << "\n";

    std::cout << "\n--- Controle des valeurs (encapsulation) ---\n";
    try {
        diallo->setNumero(120);
    } catch (const std::invalid_argument& e) {
        std::cout << "Erreur attendue : " << e.what() << "\n";
    }
    try {
        ligue.creerJoueur(*paris, "Petit", "Enzo", 22, 7, Poste::Ailier);   // numéro 7 déjà pris
    } catch (const std::invalid_argument& e) {
        std::cout << "Erreur attendue : " << e.what() << "\n";
    }

    std::cout << "\nPersonnes creees : " << Personne::getNombrePersonnes() << "\n";
    return 0;
}
