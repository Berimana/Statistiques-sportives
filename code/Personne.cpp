#include "Personne.h"
#include <stdexcept>

int Personne::compteur = 0;

Personne::Personne(const std::string& nom, const std::string& prenom, int age)
    : nom(nom),
      prenom(prenom),
      id(++compteur),
      age(verifierIntervalle(age, 14, 80, "age"))
{
}

int Personne::getId() const { return id; }
const std::string& Personne::getNom() const { return nom; }
const std::string& Personne::getPrenom() const { return prenom; }
std::string Personne::getNomComplet() const { return prenom + " " + nom; }
int Personne::getAge() const { return age; }

void Personne::setAge(int age) {
    this->age = verifierIntervalle(age, 14, 80, "age");
}

void Personne::afficher(std::ostream& os) const {
    os << "[" << getRole() << " #" << id << "] " << getNomComplet() << ", " << age << " ans";
}

int Personne::getNombrePersonnes() { return compteur; }

int Personne::verifierIntervalle(int v, int min, int max, const std::string& champ) {
    if (v < min || v > max) {
        throw std::invalid_argument(champ + " invalide : " + std::to_string(v)
                                    + " (attendu entre " + std::to_string(min)
                                    + " et " + std::to_string(max) + ")");
    }
    return v;
}

std::ostream& operator<<(std::ostream& os, const Personne& p) {
    p.afficher(os);   // appel virtuel : Joueur::afficher ou Entraineur::afficher
    return os;
}
