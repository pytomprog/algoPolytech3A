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

    Grille<unsigned int> m_carteVisites;

    // Cf algo WFD
    std::unordered_set<Vecteur2> m_affectees;
    std::vector<std::vector<Vecteur2>> m_frontieres;

    // Statistiques
    unsigned int m_compteurDeplacements;

    bool peutDecouvrir(Vecteur2 position) const;
    std::vector<Vecteur2> chercherChemin(Vecteur2 destination, bool explorer) const;

    std::vector<Vecteur2> getCasesVoisines(Vecteur2 centre) const;
    bool estFrontiere(Vecteur2 caseATester) const;
    void determinerFrontieres();
    std::vector<Vecteur2> extraireGroupeFrontiere(Vecteur2 caseDepartGroupe);
public:
    Robot(Environnement& environnement);

    const Vecteur2& getPosition() const;
    const std::unordered_set<Vecteur2>& getVictimesConnues() const;
    unsigned int getCompteurDeplacements() const;
    void observerAlentours();
    void deplacer(Vecteur2 direction, unsigned int nombreCases);
    // le chemin inclut le départ et l'arrivée et reste vide si la destination est inaccessible
    std::vector<Vecteur2> planifierTrajectoire(Vecteur2 destination) const;
    std::vector<Vecteur2> allerVers(Vecteur2 destination, const std::function<void()>& apresPas = {});
    void afficherCarteConnaissance() const;
    void afficherCarteVisites() const;

    bool choisirDestination(Vecteur2& destination);
};

#endif //ROBOT_HPP
