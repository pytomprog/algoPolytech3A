#ifndef ROBOT_HPP
#define ROBOT_HPP

#include "Vecteur2.hpp"
#include "Environnement.hpp"

#include <functional>
#include <unordered_set>

class Robot {
private:
    Vecteur2 m_position;
    Grille<TypeCase> m_carteConnaissance;
    std::unordered_set<Vecteur2> m_victimesConnues;
    Environnement& m_environnement;
    bool peutDecouvrir(Vecteur2 position) const;
    std::vector<Vecteur2> chercherChemin(Vecteur2 destination, bool explorer) const;
    
public:
    Robot(Environnement& environnement);

    const Vecteur2& getPosition() const;
    void observerAlentours();
    void deplacer(Vecteur2 direction, unsigned int nombreCases);
    // le chemin inclut le départ et l'arrivée et reste vide si la destination est inaccessible
    std::vector<Vecteur2> planifierTrajectoire(Vecteur2 destination) const;
    std::vector<Vecteur2> allerVers(Vecteur2 destination, const std::function<void()>& apresPas = {});
    void afficherCarteConnaissance() const;

    std::vector<Vecteur2> getCasesVoisines(Vecteur2 centre) const;
    bool estFrontiere(Vecteur2 caseATester) const;
    std::unordered_set<Vecteur2> determinerFrontieres();
};

#endif //ROBOT_HPP
