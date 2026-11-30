#include "Robot.hpp"

#include <sstream>
#include <string>

Robot::Robot(const Environnement& environnement) : m_environnement(environnement){
    m_position = Vecteur2(0, 0);
    m_carteConnaissance = Grille<TypeCase>(m_position, m_position, TypeCase::INCONNU);
}

const Vecteur2& Robot::getPosition() const{
    return m_position;
}

void Robot::deplacer(Vecteur2 deplacement) {
    Vecteur2 nouvellePosition = m_position + deplacement;
    if (m_environnement.deplacementValide(nouvellePosition)) {
        m_carteConnaissance.ecrireCase(nouvellePosition, TypeCase::LIBRE);
        m_position = nouvellePosition;
    }
}

void Robot::afficherCarteConnaissance() const {
     // Récupération de la chaine de caractères de la carte de connaissance
    std::ostringstream oss;
    m_carteConnaissance.afficher(oss);
    std::string carteString = oss.str();
    
    // Ajout du robot
    carteString[(2*m_carteConnaissance.getLongueur()+1)*(m_carteConnaissance.getHauteur()-1-(m_position.y-m_carteConnaissance.getPositionMin().y)) + 2*(m_position.x-m_carteConnaissance.getPositionMin().x)] = 'R';
    
    std::cout << carteString;
}   
