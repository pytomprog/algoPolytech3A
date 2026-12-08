#include <chrono>
#include <iostream>
#include <thread>

#include "AffichageCarte.hpp"
#include "Environnement.hpp"
#include "Robot.hpp"

#include <opencv2/opencv.hpp>

int main() {
    Environnement environnement;
    Robot robot(environnement);
    environnement.setRobot(&robot, Vecteur2(1, 1));
    environnement.genererRandomCarte(10,15);

    const auto pauseEntrePas = std::chrono::milliseconds(100);

    auto afficherEtape = [&] {
        // on redessine les cartes au même endroit dans le terminal
        std::cout << "\x1b[2J\x1b[H";
        //environnement.afficherCarte();
        //std::cout << std::endl;
        robot.afficherCarteConnaissance();
        std::cout << std::endl << std::flush;
        std::this_thread::sleep_for(pauseEntrePas);
    };

    auto afficherEtapeOpenCV = [&] {
        // affichage 2D
        int touche = AffichageCarte::afficher2D(environnement);
    };

    robot.observerAlentours();

    /*
    Vecteur2 destination(4, 1); // la case à droite de la victime
    afficherEtape(); // on montre aussi le robot avant son premier pas
    auto trajet = robot.allerVers(destination, afficherEtape);
    std::cout << "Trajectoire :";
    for (Vecteur2 position : trajet) {
        std::cout << " (" << position.x << ", " << position.y << ")";
    }
    std::cout << '\n';
    if (robot.getPosition() != destination) {
        std::cout << "Destination inaccessible (" << destination.x << ", " << destination.y << ")\n";
    }*/

    afficherEtape(); // on montre aussi le robot avant son premier pas
    Vecteur2 destination;
    while (robot.choisirDestination(destination)) {
        auto trajet = robot.allerVers(destination, afficherEtape);
    }
    auto trajet = robot.allerVers(Vecteur2(0, 0), afficherEtape);

    std::cout << "==================== Résultat de l'exploration ====================" << std::endl
        << robot.getVictimesConnues().size() << " victimes trouvées (sur " << environnement.getVictimes().size() << " victimes au total) dont voici la position dans le système de coordonnées du robot:" << std::endl;
    for (const auto& victime : robot.getVictimesConnues())
        std::cout << "  - Victime en (" << victime.x << ", " << victime.y << ")" << std::endl;
    std::cout << robot.getCompteurDeplacements() << " déplacements au total" << std::endl
        << std::endl;

    environnement.afficherCarte();
    std::cout << std::endl;
    robot.afficherCarteConnaissance();
    std::cout << std::endl;
    robot.afficherCarteVisites();

    cv::destroyAllWindows();
}
