#ifndef AFFICHAGE_CARTE_HPP
#define AFFICHAGE_CARTE_HPP

#include "Environnement.hpp"
#include "Robot.hpp"
#include <opencv2/core.hpp>

class AffichageCarte {
public:

    //fct pour la carte principale
    static int afficher2D(const Environnement& environnement, int tailleCase = 40);

    //Fct mini carte
    static void dessinerMiniCarte(cv::Mat& image, const Environnement& environnement);

    //fct actu position robot et carte
    static void actualiserMiniCarte(cv::Mat& image, const Environnement& environnement);
};

#endif