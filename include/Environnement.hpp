#ifndef ENVIRONNEMENT_HPP
#define ENVIRONNEMENT_HPP

#include "Configuration.hpp"
#include "Grille.hpp"

#include <optional>
#include <unordered_set>
#include <vector>

class Robot;

class Environnement {
private:
    Grille<TypeCase> m_carte;
    std::unordered_set<Vecteur2> m_positionVictimes;
    Robot* m_robotPtr = nullptr;
    Vecteur2 m_robotDecallage; // Transformation du repère fixe par rapport au repère mobile du robot
	int borneMin = 5, borneMax = 10; //taille de map

    void genererCarte();
    void genererVictimes();
    int aleatoireLL(int bornMin, int borneMax);
	std::vector<int> genererSalle();
	std::vector<int> genererCouloire(int lP, int hP);
public:
    Environnement();
    void afficherCarte() const;
    void setRobot(Robot* robotPtr, Vecteur2 positionRobotRepereFixe);
	const Grille<TypeCase>& getCarte() const;
	const std::unordered_set<Vecteur2>& getVictimes() const;
    std::optional <Vecteur2> getPositionRobot() const;
    void observationsRobot(Grille<TypeCase>& casesProches, std::unordered_set<Vecteur2>& victimesProches);
    bool deplacementValide(Vecteur2 positionRobotRepereMobile) const;
    
	void genererRandomCarte(std::optional<int> nbSalles = std::nullopt, std::optional<int> nbVictimes = std::nullopt); //nullopt pour aucune valeur
};

#endif //ENVIRONNEMENT_HPP
