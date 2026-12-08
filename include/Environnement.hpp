#ifndef ENVIRONNEMENT_HPP
#define ENVIRONNEMENT_HPP

#include "Configuration.hpp"
#include "Grille.hpp"

#include <unordered_set>

class Robot;

class Environnement {
private:
    Grille<TypeCase> m_carte;
    std::unordered_set<Vecteur2> m_positionVictimes;
    Robot* m_robotPtr = nullptr;
    Vecteur2 m_robotDecallage; // Transformation du repère fixe par rapport au repère mobile du robot

    void genererCarte();
    void genererVictimes();
public:
    Environnement();
    void afficherCarte() const;
    void setRobot(Robot* robotPtr, Vecteur2 positionRobotRepereFixe);
    void observationsRobot(Grille<TypeCase>& casesProches, std::unordered_set<Vecteur2>& victimesProches);
    bool deplacementValide(Vecteur2 positionRobotRepereMobile) const;
};

#endif //ENVIRONNEMENT_HPP
