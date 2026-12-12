// Phase 2 : chaque exigence du cahier des charges (E1 à E9) est montrée en action.
#include "Championnat.h"
#include <algorithm>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void titre(const std::string& texte) {
    std::cout << "\n" << std::string(64, '=') << "\n " << texte << "\n" << std::string(64, '=') << "\n";
}

// Exécute une action qui DOIT être refusée et affiche le message de l'exception.
// std::function passée par référence constante : pas de copie de l'action.
void doitEchouer(const std::string& description, const std::function<void()>& action) {
    try {
        action();
        std::cout << "  [!] " << description << " : accepte (inattendu)\n";
    } catch (const std::exception& e) {
        std::cout << "  Refuse - " << description << "\n      -> " << e.what() << "\n";
    }
}

// Moyenne d'un total sur le nombre de matchs joués (0 si aucun match)
double moyenne(int total, int matchs) {
    return matchs == 0 ? 0.0 : static_cast<double>(total) / matchs;
}

// E9 : références constantes -> ni copie des joueurs, ni modification possible
void comparerJoueurs(const Joueur& a, const Joueur& b) {
    std::cout << "  " << std::left << std::setw(16) << "par match" << std::setw(18) << a.getNomMaillot()
              << b.getNomMaillot() << "\n" << std::right;
    auto ligne = [](const std::string& libelle, double va, double vb) {
        std::cout << "  " << std::left << std::setw(16) << libelle << std::right << std::setw(6) << va
                  << std::setw(18) << vb << (va > vb ? "   <" : (vb > va ? "   >" : "   =")) << "\n";
    };
    ligne("points", a.moyennePoints(), b.moyennePoints());
    ligne("rebonds", moyenne(a.getTotalRebonds(), a.getMatchsJoues()), moyenne(b.getTotalRebonds(), b.getMatchsJoues()));
    ligne("passes", moyenne(a.getTotalPasses(), a.getMatchsJoues()), moyenne(b.getTotalPasses(), b.getMatchsJoues()));
    ligne("evaluation", a.evaluation(), b.evaluation());
}

}  // namespace

int main() {
    std::cout << std::fixed << std::setprecision(1);
    try {
        Championnat ligue("Ligue Universitaire de Basket", "2026-2027");

        // ------------------------------------------------------------------
        titre("[E8] Lecture des fichiers texte du dossier donnees/");
        ligue.chargerDonnees("donnees");
        std::cout << "  " << ligue.getEquipes().size() << " equipes, "
                  << Personne::getNombrePersonnes() << " personnes, "
                  << ligue.getMatchs().size() << " matchs charges et enregistres.\n";

        Equipe* paris    = ligue.getEquipes()[0].get();
        Equipe* lyon     = ligue.getEquipes()[1].get();
        Equipe* grenoble = ligue.getEquipes()[3].get();

        // ------------------------------------------------------------------
        titre("[E1-E2] 7 classes, chacune dans son .h et son .cpp");
        std::cout << "  Personne (abstraite), Joueur, Entraineur, Equipe, Match,\n"
                     "  PerformanceMatch, Championnat + l'enumeration Poste (dans Joueur.h).\n";

        // ------------------------------------------------------------------
        titre("[E3] Encapsulation : les mutateurs controlent les valeurs");
        Joueur* diallo = paris->trouverJoueur(7);
        int avant = Personne::getNombrePersonnes();
        doitEchouer("numero de maillot 120", [&] { diallo->setNumero(120); });
        doitEchouer("age de 9 ans", [&] { diallo->setAge(9); });
        doitEchouer("numero 7 deja pris a Paris",
                    [&] { ligue.creerJoueur(*paris, "Petit", "Leo", 20, 7, Poste::Ailier); });
        doitEchouer("deuxieme entraineur pour Paris",
                    [&] { ligue.creerEntraineur(*paris, "Roy", "Paul", 50); });
        doitEchouer("une equipe contre elle-meme", [&] { Match m(paris, paris, "2026-11-01"); });
        doitEchouer("date mal formee", [&] { Match m(paris, lyon, "01/11/2026"); });
        doitEchouer("match nul 80-80", [&] { Match m(paris, lyon, "2026-11-01"); m.enregistrerResultat(80, 80); });
        doitEchouer("ligne de stats d'un joueur de Grenoble dans Paris-Lyon", [&] {
            Match m(paris, lyon, "2026-11-01");
            m.ajouterPerformance(PerformanceMatch(grenoble->trouverJoueur(50), 30, 10, 5, 2));
        });
        doitEchouer("150 points dans un match", [&] { PerformanceMatch p(diallo, 30, 150, 5, 5); });
        std::cout << "  Personnes creees avant/apres ces essais : " << avant << " / "
                  << Personne::getNombrePersonnes() << " (aucun objet refuse n'a ete compte)\n";

        // ------------------------------------------------------------------
        titre("[E4] Constructeurs : surcharge, valeurs par defaut, liste d'initialisation");
        Championnat demo("Tournoi de demonstration", "2026");
        Equipe* nice = demo.creerEquipe("Dauphins de Nice", "Nice");
        Joueur* leo = demo.creerJoueur(*nice, "Martin", "Leo", 20, 4, Poste::Meneur);    // taille par defaut
        Entraineur* coach = demo.creerEntraineur(*nice, "Blanc", "Julie", 38);            // experience par defaut
        PerformanceMatch banc(leo);                        // constructeur a 1 argument : ligne vide
        PerformanceMatch complete(leo, 31, 22, 4, 8);     // constructeur complet
        std::cout << "  Valeurs par defaut  : " << *leo << "\n";
        std::cout << "                        " << *coach << "\n";
        std::cout << "  PerformanceMatch(j) : " << banc << "\n";
        std::cout << "  PerformanceMatch(j, 31, 22, 4, 8) : " << complete << "\n";

        // ------------------------------------------------------------------
        titre("[E5] Operateurs surcharges, utilises par std::sort et std::max_element");
        std::cout << "  Classement (Equipe::operator< : % de victoires, puis differentiel)\n";
        int rang = 1;
        for (const Equipe* e : ligue.classement()) {
            std::cout << "   " << rang++ << ". " << std::left << std::setw(22) << e->getNom() << std::right
                      << e->getVictoires() << "V-" << e->getDefaites() << "D  " << std::setw(6)
                      << e->pourcentageVictoires() << " %  diff " << std::showpos << e->differentiel()
                      << std::noshowpos << "\n";
        }
        std::cout << "\n  Meilleurs marqueurs (Joueur::operator< : points par match)\n";
        std::vector<Joueur*> top = ligue.meilleursMarqueurs(5);
        for (std::size_t i = 0; i < top.size(); ++i) {
            std::cout << "   " << i + 1 << ". " << std::left << std::setw(10) << top[i]->getNomMaillot()
                      << std::right << std::setw(5) << top[i]->moyennePoints() << " pts/match ("
                      << top[i]->getMatchsJoues() << " matchs)\n";
        }
        std::cout << "\n  Calendrier melange puis trie par date (Match::operator<)\n";
        std::vector<Match> calendrier = ligue.getMatchs();
        std::reverse(calendrier.begin(), calendrier.end());
        std::sort(calendrier.begin(), calendrier.end());
        for (const Match& m : calendrier) {
            const PerformanceMatch* mvp = m.meilleurePerformance();   // PerformanceMatch::operator<
            std::cout << "   " << m.getDate() << "  " << std::left << std::setw(21) << m.getDomicile()->getNom()
                      << std::right << std::setw(3) << m.getScoreDomicile() << "-" << std::left << std::setw(3)
                      << m.getScoreExterieur() << std::setw(21) << m.getExterieur()->getNom() << std::right
                      << " MVP " << mvp->getJoueur()->getNomMaillot() << " (eval " << mvp->evaluation() << ")\n";
        }
        Joueur* kone = paris->trouverJoueur(12);
        Joueur* okafor = lyon->trouverJoueur(33);
        std::cout << "\n  Joueur::operator== (meme identifiant) : meilleur marqueur == #33 de Lyon ? "
                  << (*top[0] == *okafor ? "oui" : "non") << " ; == #12 de Paris ? "
                  << (*top[0] == *kone ? "oui" : "non") << "\n";
        std::cout << "\n  Comparaison de deux pivots :\n";
        comparerJoueurs(*kone, *okafor);

        // ------------------------------------------------------------------
        titre("[E6] Relations entre classes");
        std::cout << "  Composition Match <>-- PerformanceMatch (feuille de stats du 1er match) :\n  "
                  << ligue.getMatchs()[0] << "\n";
        std::cout << "\n  Agregation Equipe <>-- Joueur : transfert de #15 de Lyon a Grenoble\n";
        Joueur* ndiaye = lyon->trouverJoueur(15);
        lyon->retirerJoueur(15);
        grenoble->ajouterJoueur(ndiaye);
        std::cout << "  " << *lyon << "\n  " << *grenoble << "\n";
        std::cout << "  Le joueur existe toujours apres son depart : " << *ndiaye << "\n";
        std::cout << "\n  Heritage : un Joueur et un Entraineur sont des Personne (role : "
                  << static_cast<Personne*>(diallo)->getRole() << ", "
                  << static_cast<Personne*>(paris->getEntraineur())->getRole() << ")\n";

        // ------------------------------------------------------------------
        titre("[E7] Polymorphisme : afficher() appele a travers Personne&");
        ligue.afficherPersonnes(std::cout);

        // ------------------------------------------------------------------
        titre("[E8] Ecriture : sauvegarde du classement dans donnees/classement.txt");
        ligue.sauvegarderClassement("donnees/classement.txt");
        std::ifstream relu("donnees/classement.txt");
        std::string ligneFichier;
        while (std::getline(relu, ligneFichier)) std::cout << "  " << ligneFichier << "\n";

        // ------------------------------------------------------------------
        titre("[E9] Pointeurs, methodes const, passages par valeur et par reference");
        Match amical(nice, paris, "2026-12-20");
        std::cout << "  Pointeur nul comme reponse : vainqueur d'un match non joue = "
                  << (amical.getVainqueur() == nullptr ? "nullptr" : "?") << "\n";
        std::cout << "  Pointeur non nul : vainqueur du 1er match = "
                  << ligue.getMatchs()[0].getVainqueur()->getNom() << "\n";
        const Equipe& lecture = *paris;   // reference const : seules les methodes const sont appelables
        std::cout << "  Methode const via reference const : " << lecture.getNom() << " a "
                  << lecture.pourcentageVictoires() << " % de victoires\n";
        demo.ajouterMatch(amical);        // passage par valeur : le championnat garde sa propre copie
        std::cout << "  ajouterMatch(Match m) par valeur : copie stockee (" << demo.getMatchs().size()
                  << " match), l'original reste utilisable (" << amical.getDate() << ")\n";

        std::cout << "\nFin de la demonstration.\n";
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
    return 0;
}
