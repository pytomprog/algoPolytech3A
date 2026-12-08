#include "Environnement.hpp"

#include "Robot.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>

Environnement::Environnement() {
    genererCarte();
    genererVictimes();
}

void Environnement::genererCarte() {
    unsigned int longueur = 7, hauteur = 5;
    m_carte = Grille<TypeCase>(Vecteur2(0, 0), Vecteur2(longueur-1, hauteur-1), TypeCase::MUR);
    m_carte.ecrireCases(Vecteur2(1, 1), Vecteur2(longueur-2, hauteur-2), TypeCase::LIBRE);
    m_carte.ecrireCase(Vecteur2(2, 2), TypeCase::MUR);
    m_carte.ecrireCase(Vecteur2(4, 3), TypeCase::MUR);
}

void Environnement::genererVictimes() {
    m_positionVictimes.emplace(Vecteur2(4, 2));
}

void Environnement::afficherCarte() const {
    // Récupération de la chaine de caractères de la carte 
    std::ostringstream oss;
    m_carte.afficher(oss);
    std::string carteString = oss.str();

    // Ajout des victimes
    for (auto positionVictime: m_positionVictimes) {
        positionVictime = positionVictime - m_carte.getPositionMin();
        carteString[(2*m_carte.getLongueur()+1)*(m_carte.getHauteur()-1-positionVictime.y) + 2*positionVictime.x] = 'V';
    }

    // Ajout du robot
    if (m_robotPtr) {
        Vecteur2 positionRobotRepereFixe = m_robotDecallage + m_robotPtr->getPosition();
        carteString[(2*m_carte.getLongueur()+1)*(m_carte.getHauteur()-1-positionRobotRepereFixe.y) + 2*positionRobotRepereFixe.x] = 'R';
    }
    
    std::cout << carteString;
}

void Environnement::setRobot(Robot* robotPtr, Vecteur2 positionRobotRepereFixe) {
    m_robotPtr = robotPtr;

    m_robotDecallage = positionRobotRepereFixe - m_robotPtr->getPosition();
}

void Environnement::observationsRobot(Grille<TypeCase>& casesProches, std::unordered_set<Vecteur2>& victimesProches) {
    int distanceObservation = 1;
    
    casesProches = Grille<TypeCase>(Vecteur2(-1, -1), Vecteur2(1, 1), TypeCase::INCONNU);
    Vecteur2 centre = m_robotDecallage + m_robotPtr->getPosition();
    for (int dy = -distanceObservation; dy <= distanceObservation; ++dy) {
        for (int dx = -distanceObservation; dx <= distanceObservation; ++dx) {
            casesProches.ecrireCase(Vecteur2(dx, dy), m_carte.lireCase(centre + Vecteur2(dx, dy)));
        }
    }

    victimesProches.clear();
    for (const auto& victime : m_positionVictimes) {
        if (victime.x >= centre.x - distanceObservation &&
            victime.x <= centre.x + distanceObservation &&
            victime.y >= centre.y - distanceObservation &&
            victime.y <= centre.y + distanceObservation)
        {
            victimesProches.insert(victime - m_robotDecallage);
        }
    }
}

bool Environnement::deplacementValide(Vecteur2 positionRobotRepereMobile) const {
    if (!m_robotPtr) {
        return false;
    }

    Vecteur2 position = m_robotDecallage + positionRobotRepereMobile;
    TypeCase type = m_carte.lireCase(position);
    bool caseLibre = (type == TypeCase::LIBRE);
    return caseLibre;
}
