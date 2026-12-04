#include "Robot.hpp"

#include <algorithm>
#include <cstdlib>
#include <map>
#include <sstream>
#include <string>

Robot::Robot(const Environnement& environnement) : m_environnement(environnement){
    m_position = Vecteur2(0, 0);
    m_carteConnaissance = Grille<TypeCase>(m_position, m_position, TypeCase::INCONNU);
    m_carteConnaissance.ecrireCase(m_position, TypeCase::LIBRE);
}

const Vecteur2& Robot::getPosition() const{
    return m_position;
}

void Robot::observerAlentours() {
    // les deux boucles couvrent le carré de trois cases sur trois autour du robot
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            Vecteur2 decalage(dx, dy);
            TypeCase type = m_environnement.observerCase(decalage);
            // une victime vue ici reste sur la carte quand le robot s'éloigne
            m_carteConnaissance.ecrireCase(m_position + decalage, type);
        }
    }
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

        m_position = nouvellePosition;
        observerAlentours();
    }
}

std::vector<Vecteur2> Robot::planifierTrajectoire(Vecteur2 destination) const {
    return chercherChemin(destination, false);
}

bool Robot::peutDecouvrir(Vecteur2 position) const {
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (m_carteConnaissance.lireCase(position + Vecteur2(dx, dy)) == TypeCase::INCONNU) {
                return true;
            }
        }
    }
    return false;
}

std::vector<Vecteur2> Robot::chercherChemin(Vecteur2 destination, bool explorer) const {
    TypeCase arrivee = m_carteConnaissance.lireCase(destination);
    if (arrivee == TypeCase::MUR || (!explorer && arrivee == TypeCase::INCONNU)) {
        return {};
    }

    struct Etape {
        int pasDepuisDepart;
        Vecteur2 precedente;
    };

    // à score égal on essaie les voisins dans cet ordre
    const Vecteur2 directions[] = {{1, 0}, {-1, 0},{0, 1}, {0, -1}};
    auto distanceRestante = [destination](Vecteur2 position) {
        return std::abs(static_cast<long long>(position.x) - destination.x)
             + std::abs(static_cast<long long>(position.y) - destination.y);
    };

    std::map<Vecteur2, Etape> etapes;
    etapes[m_position] = {0, m_position};
    // la première case a le plus petit total de pas parcourus et de pas estimés
    std::multimap<long long, Vecteur2> aExplorer;
    aExplorer.emplace(distanceRestante(m_position), m_position);
    Vecteur2 cible = m_position;

    while (!aExplorer.empty()) {
        auto [priorite, position] = *aExplorer.begin();
        aExplorer.erase(aExplorer.begin());
        int pasDepuisDepart = etapes.at(position).pasDepuisDepart;
        if (priorite != pasDepuisDepart + distanceRestante(position)) {
            continue;
        }

        if (position == destination) {
            cible = destination;
            break;
        }
        // si le chemin complet manque on vise une case libre d'où on verra du nouveau
        if (explorer && cible == m_position && position != m_position && peutDecouvrir(position)) {
            cible = position;
            if (arrivee == TypeCase::INCONNU) {
                break;
            }
        }

        for (Vecteur2 direction : directions) {
            Vecteur2 voisine = position + direction;
            TypeCase type = m_carteConnaissance.lireCase(voisine);
            // on peut aussi passer sur une case où on a vu une victime
            if (type != TypeCase::LIBRE && type != TypeCase::VICTIME) {
                continue;
            }
            int nouveauCout = pasDepuisDepart + 1;
            auto connue = etapes.find(voisine);
            if (connue == etapes.end() || nouveauCout < connue->second.pasDepuisDepart) {
                etapes[voisine] = {nouveauCout, position};
                aExplorer.emplace(nouveauCout + distanceRestante(voisine), voisine);
            }
        }
    }
    if (cible == m_position && cible != destination) {
        return {};
    }
    // on part de la cible et on remonte de case en case jusqu'au robot
    std::vector<Vecteur2> chemin = {cible};
    while (cible != m_position) {
        cible = etapes.at(cible).precedente;
        chemin.push_back(cible);
    }
    std::reverse(chemin.begin(), chemin.end());
    return chemin;
}

std::vector<Vecteur2> Robot::allerVers(Vecteur2 destination, const std::function<void()>& apresPas) {
    std::vector<Vecteur2> trajet = {m_position};
    while (m_position != destination) {
        auto chemin = chercherChemin(destination, true);
        if (chemin.size() < 2) {
            break;
        }
        // un seul pas puis on recalcule avec ce qu'on vient de voir
        deplacer(chemin[1] - m_position, 1);
        if (m_position != chemin[1]) {
            break;
        }
        trajet.push_back(m_position);
        if (apresPas) {
            apresPas();
        }
    }
    return trajet;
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
