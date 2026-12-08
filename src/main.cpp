#include <chrono>
#include <iostream>
#include <thread>

#include "Environnement.hpp"
#include "Robot.hpp"

int main() {
    Environnement environnement;
    Robot robot(environnement);
    environnement.setRobot(&robot, Vecteur2(1, 1));
    robot.observerAlentours();

    const auto pauseEntrePas = std::chrono::milliseconds(400);

    auto afficherEtape = [&] {
        // on redessine les cartes au même endroit dans le terminal
        std::cout << "\x1b[2J\x1b[H";
        environnement.afficherCarte();
        std::cout << std::endl;
        robot.afficherCarteConnaissance();
        std::cout << std::endl << std::flush;
        std::this_thread::sleep_for(pauseEntrePas);
    };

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
    std::unordered_set<Vecteur2> frontieres = robot.determinerFrontieres();
    while (frontieres.size() > 0) {
        auto trajet = robot.allerVers(*frontieres.begin(), afficherEtape);
        frontieres = robot.determinerFrontieres();
    }
}
