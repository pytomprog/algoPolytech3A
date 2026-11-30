#include <iostream>

#include "Environnement.hpp"
#include "Robot.hpp"

int main() {
    Environnement environnement;
    Robot robot(environnement);
    environnement.setRobot(&robot, Vecteur2(1, 1));

    Vecteur2 deplacement(2, 1); // (droite, haut)
    robot.deplacer(deplacement);

    environnement.afficherCarte();
    std::cout << std::endl;
    robot.afficherCarteConnaissance();
}
