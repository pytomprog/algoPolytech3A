#ifndef GRILLE_HPP
#define GRILLE_HPP

#include "Vecteur2.hpp"

#include <algorithm>
#include <concepts>
#include <iostream>
#include <functional>
#include <vector>

template <typename T>
concept Affichable = requires(std::ostream& os, T& t) {
    os << t;
};

template <Affichable T>
class Grille {
private:
    Vecteur2 m_positionMin; // Position du coin inférieur gauche du contenu de la grille
    Vecteur2 m_positionMax; // Position du coin supérieur droit du contenu de la grille
    Vecteur2 m_taille;
    T m_valeurParDefaut; // Valeur par défaut du contenu de la grille
    std::vector<std::vector<T>> m_contenu;
    int m_marge; // Nombre de colonnes ou de lignes qu'il faut ajouter en plus lors d'un redimensionnement automatique avec la valeur par défaut 

public:
    Grille();
    Grille(Vecteur2 positionMin, Vecteur2 positionMax, T valeurParDefaut, int marge = 0);
    
    void afficher(std::ostream& os = std::cout, std::function<std::string(T)> displayFunc = nullptr) const;
    Vecteur2 getPositionMin() const;
    Vecteur2 getPositionMax() const;
    Vecteur2 getTaille() const;
    unsigned int getLongueur() const;
    unsigned int getHauteur() const;
    T lireCase(Vecteur2 position) const;
    void ecrireCase(Vecteur2 position, T nouvelleValeur);
    void ecrireCases(Vecteur2 position1, Vecteur2 position2, T nouvelleValeur);
    void agrandir(Vecteur2 nouvellePositionMin, Vecteur2 nouvellePositionMax);
};

#include "Grille.tpp"

#endif //GRILLE_HPP