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
    m_positionVictimes.push_back(Vecteur2(4, 2));
}

void Environnement::afficherCarte() const {
    // Récupération de la chaine de caractères de la carte 
    std::ostringstream oss;
    m_carte.afficher(oss);
    std::string carteString = oss.str();

    // Ajout des victimes
    for (const auto& positionVictime: m_positionVictimes) {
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
    m_robotPtr->observerAlentours();
}

TypeCase Environnement::observerCase(Vecteur2 decalage) const {
    if (!m_robotPtr || decalage.x < -1 || decalage.x > 1 || decalage.y < -1 || decalage.y > 1) {
        return TypeCase::INCONNU;
    }

    Vecteur2 centre = m_robotDecallage + m_robotPtr->getPosition();
    Vecteur2 caseVue = centre + decalage;
    // on cherche une victime seulement sur la case que le robot regarde
    if (std::find(m_positionVictimes.begin(), m_positionVictimes.end(), caseVue) != m_positionVictimes.end()) {
        return TypeCase::VICTIME;
    }
    return m_carte.lireCase(caseVue);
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
