#include <iostream>

#include "Environnement.hpp"
#include "Robot.hpp"

int main() {
    Environnement environnement;
    Robot robot(environnement);
    environnement.setRobot(&robot, Vecteur2(1, 1));

    robot.deplacer(Vecteur2(0, 1), 1); // x y
    robot.deplacer(Vecteur2(1, 0), 1); // Le mur bloque le troisième pas

    environnement.afficherCarte();
    std::cout << std::endl;
    robot.afficherCarteConnaissance();
}
