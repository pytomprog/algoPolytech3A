#include "Robot.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <queue>

Robot::Robot(Environnement& environnement) : m_environnement(environnement){
    m_position = Vecteur2(0, 0);
    m_carteConnaissance = Grille<TypeCase>(m_position, m_position, TypeCase::INCONNU, 1);
    m_carteVisites = Grille<unsigned int>(m_position, m_position, 0, 0);
    m_carteConnaissance.ecrireCase(m_position, TypeCase::LIBRE);
    m_compteurDeplacements = 0;
}

const Vecteur2& Robot::getPosition() const{
    return m_position;
}

const std::unordered_set<Vecteur2>& Robot::getVictimesConnues() const {
    return m_victimesConnues;
}

unsigned int Robot::getCompteurDeplacements() const {
    return m_compteurDeplacements;
}

void Robot::observerAlentours() {
    Grille<TypeCase> casesProches;
    std::unordered_set<Vecteur2> victimesProches;
    m_environnement.observationsRobot(casesProches, victimesProches);

    for (int dy = casesProches.getPositionMin().y; dy <= casesProches.getPositionMax().y; ++dy) {
        for (int dx = casesProches.getPositionMin().x; dx <= casesProches.getPositionMax().x; ++dx) {
            m_carteConnaissance.ecrireCase(m_position + Vecteur2(dx, dy), casesProches.lireCase(Vecteur2(dx, dy)));
        }
    }

    for (const auto& victime : victimesProches) {
        m_victimesConnues.insert(victime);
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
        ++m_compteurDeplacements;
        m_carteVisites.ecrireCase(m_position, m_carteVisites.lireCase(m_position)+1);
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
            if (type != TypeCase::LIBRE) {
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
    std::cout << "Carte de connaissance du robot :" << std::endl;

    // Récupération de la chaine de caractères de la carte de connaissance
    std::ostringstream oss;
    m_carteConnaissance.afficher(oss);
    std::string carteString = oss.str();
    
    // Ajout des victimes
    for (auto positionVictime: m_victimesConnues) {
        positionVictime = positionVictime - m_carteConnaissance.getPositionMin();
        carteString[(2*m_carteConnaissance.getLongueur()+1)*(m_carteConnaissance.getHauteur()-1-positionVictime.y) + 2*positionVictime.x] = 'V';
    }

    // Ajout du robot
    carteString[(2*m_carteConnaissance.getLongueur()+1)*(m_carteConnaissance.getHauteur()-1-(m_position.y-m_carteConnaissance.getPositionMin().y)) + 2*(m_position.x-m_carteConnaissance.getPositionMin().x)] = 'R';
    
    std::cout << carteString;
}

void Robot::afficherCarteVisites() const {
    std::cout << "Carte de visites du robot (nombre de fois que le robot est passé pour chaque case) :" << std::endl;
    m_carteVisites.afficher(std::cout, [](unsigned int valeur) {
        return (valeur > 0 ? std::to_string(valeur) : " ");
    });
}

std::array<Vecteur2, 4> DIRECTIONS = {
    Vecteur2(0, 1), // Haut
    Vecteur2(1, 0), // Droite
    Vecteur2(0, -1), // Bas
    Vecteur2(-1, 0) // Gauche
};

std::vector<Vecteur2> Robot::getCasesVoisines(Vecteur2 centre) const {
    std::vector<Vecteur2> casesVoisines;
    for (const auto& direction : DIRECTIONS) {
        Vecteur2 voisine = centre + direction;
        if (voisine.x >= m_carteConnaissance.getPositionMin().x &&
            voisine.x <= m_carteConnaissance.getPositionMax().x &&
            voisine.y >= m_carteConnaissance.getPositionMin().y &&
            voisine.y <= m_carteConnaissance.getPositionMax().y)
        {
            casesVoisines.push_back(voisine);
        }
    }
    return casesVoisines;
}

bool Robot::estFrontiere(Vecteur2 caseATester) const {
    if (m_carteConnaissance.lireCase(caseATester) != TypeCase::INCONNU) {
        return false;
    }
    const std::vector<Vecteur2>& caseVoisines(getCasesVoisines(caseATester));
    return std::any_of(caseVoisines.begin(), caseVoisines.end(), [this](Vecteur2 voisine) {
        return this->m_carteConnaissance.lireCase(voisine) == TypeCase::LIBRE;
    });
}

void Robot::determinerFrontieres() {
    Vecteur2 caseDepart = m_position;
    if (m_carteConnaissance.lireCase(caseDepart) != TypeCase::LIBRE)
        throw std::runtime_error("La case de départ doit être libre");

    std::queue<Vecteur2> fileCarte;
    fileCarte.push(caseDepart);
    std::unordered_set<Vecteur2> ajoutees = { caseDepart };
    m_affectees.clear();
    m_frontieres.clear();
    
    while (!fileCarte.empty()) {
        Vecteur2 caseActuelle = fileCarte.front();
        fileCarte.pop();
        for (const auto& voisine : getCasesVoisines(caseActuelle)) {
            if (m_carteConnaissance.lireCase(voisine) == TypeCase::LIBRE && !ajoutees.contains(voisine)) {
                ajoutees.insert(voisine);
                fileCarte.push(voisine);
            } else if (estFrontiere(voisine) && !m_affectees.contains(voisine)) {
                m_frontieres.emplace_back(std::move(extraireGroupeFrontiere(voisine)));
            }
        }
    }

    /*std::cout << m_frontieres.size() << " frontières :" << std::endl;
    for (const auto& frontiere : m_frontieres)
        std::cout << " - " << frontiere.size() << std::endl;*/
}

std::vector<Vecteur2> Robot::extraireGroupeFrontiere(Vecteur2 caseDepartGroupe) {
    std::queue<Vecteur2> fileFrontiere;
    fileFrontiere.push(caseDepartGroupe);
    std::vector<Vecteur2> groupe = { caseDepartGroupe };
    m_affectees.insert(caseDepartGroupe);

    while (!fileFrontiere.empty()) {
        Vecteur2 caseActuelle = fileFrontiere.front();
        fileFrontiere.pop();
        for (const auto& voisine : getCasesVoisines(caseActuelle)) {
            if (estFrontiere(voisine) && !m_affectees.contains(voisine)) {
                m_affectees.insert(voisine);
                groupe.push_back(voisine);
                fileFrontiere.push(voisine);
            }
        }
    }

    return groupe;
}

bool Robot::choisirDestination(Vecteur2& destination) {
    determinerFrontieres();
    if (m_frontieres.size() == 0) // Aucune frontière donc aucune destination
        return false;

    unsigned int meilleureDistance = std::numeric_limits<unsigned int>::max();
    for (const auto& frontiere : m_frontieres) {
        for (const auto& caseFrontiere : frontiere) {
            Vecteur2 differencePosition = caseFrontiere - m_position;
            unsigned int distance = std::abs(differencePosition.x) + std::abs(differencePosition.y);// Distance de Manhattan
            if (distance < meilleureDistance) {
                meilleureDistance = distance;
                destination = caseFrontiere;
            }
        }
    }

    return true;
}