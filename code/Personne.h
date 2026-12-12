#ifndef PERSONNE_H
#define PERSONNE_H

#include <iostream>
#include <string>

// Classe ABSTRAITE (getRole() est virtuelle pure) : on ne crée jamais une
// "Personne" seule, uniquement des Joueur ou des Entraineur.
class Personne {
public:
    Personne(const std::string& nom, const std::string& prenom, int age);
    virtual ~Personne() = default;   // virtuel : destruction correcte via un Personne*

    // Copie interdite : chaque personne possède un identifiant unique,
    // une copie produirait deux personnes avec le même id.
    Personne(const Personne&) = delete;
    Personne& operator=(const Personne&) = delete;

    // --- Accesseurs (const : ne modifient pas l'objet) ---
    int getId() const;
    const std::string& getNom() const;      // référence const : pas de copie de la chaîne
    const std::string& getPrenom() const;
    std::string getNomComplet() const;
    int getAge() const;

    // --- Mutateur (contrôle la valeur reçue) ---
    void setAge(int age);

    // --- Polymorphisme ---
    virtual std::string getRole() const = 0;           // virtuelle pure
    virtual void afficher(std::ostream& os) const;     // redéfinie par les classes filles

    static int getNombrePersonnes();

    // Appelle afficher() : l'affichage est donc polymorphe
    friend std::ostream& operator<<(std::ostream& os, const Personne& p);

protected:
    // protected : lus directement par les classes dérivées (ex. Joueur::getNomMaillot),
    // mais toujours invisibles depuis l'extérieur de la hiérarchie.
    std::string nom;
    std::string prenom;

    // Outil de validation partagé avec les classes dérivées (Joueur, Entraineur)
    static int verifierIntervalle(int v, int min, int max, const std::string& champ);

private:
    int id;                // unique, attribué automatiquement
    int age;
    static int compteur;   // attribut static : nombre de personnes créées
};

#endif
