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

void Robot::deplacer(Vecteur2 direction, unsigned int nombreCases) {
    // un pas à la fois sur un seul axe
    bool directionHorizontale = (direction.x == -1 || direction.x == 1) && direction.y == 0;
    bool directionVerticale = (direction.y == -1 || direction.y == 1) && direction.x == 0;
    if (!directionHorizontale && !directionVerticale) {
        return;
    }

    for (unsigned int pas = 0; pas < nombreCases; ++pas) {
        Vecteur2 nouvellePosition = m_position + direction;
        // si la prochaine case est bloquée on s'arrête ici
        if (!m_environnement.deplacementValide(nouvellePosition)) {
            break;
        }

        // on garde en mémoire la case où on vient d'arriver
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
