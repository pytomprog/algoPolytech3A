#include "AffichageCarte.hpp"

#include <opencv2/opencv.hpp>
#include <algorithm>

using namespace cv;

namespace {

	//Couleurs pour l'affichage
	const Scalar SOL(220, 220, 220);
	const Scalar MUR(60, 60, 60);
	const Scalar GRILLE(150, 150, 150);
	const Scalar ROBOT(40, 200, 40);
	const Scalar VICTIME(30, 30, 230);
	const Scalar TEXTE(20, 20, 20);

	//Dimensions de la mini carte
	const int MINI_LARGEUR = 180;
	const int MINI_HAUTEUR = 140;

	// Dessiner les victimes et le robot sur la carte principale
	void dessinerElements2D(

		Mat& image,
		const Environnement& env,

		int tailleCase,
		int marge
		
    ) {
		const auto& carte = env.getCarte();
		Vecteur2 min = carte.getPositionMin();

		// Victimes
		for ( const auto& v : env.getVictimes() ) {

			int x = marge + (v.x - min.x) * tailleCase + tailleCase / 2;

			int y = marge + ( carte.getHauteur() - 1

					- (v.y - min.y)) * tailleCase

					+ tailleCase / 2;
			//Parametres du cercle des victimes
			circle(image, Point(x, y), tailleCase / 4,
					VICTIME, FILLED );
		}

		// Robot
		auto robot = env.getPositionRobot();

		if ( robot.has_value() ) {

			int x = marge + (robot->x - min.x) * tailleCase
					+ tailleCase / 2;

			int y = marge + (carte.getHauteur() - 1
					- (robot->y - min.y)) * tailleCase
					+ tailleCase / 2;

			circle( image, Point(x, y), tailleCase / 3,
					ROBOT, FILLED );

			putText( image, "R", Point(x - 6, y + 6),
					FONT_HERSHEY_SIMPLEX, 0.5,
					Scalar(255, 255, 255), 1 );
		}
	}
}



// Mini carte

void AffichageCarte::dessinerMiniCarte(
	Mat& image,
	const Environnement& env
) {
	//Position en haut à droite de la fenêtre
	int x = image.cols - MINI_LARGEUR - 20;
	int y = 20;

	Rect zoneMiniCarte( x, y, MINI_LARGEUR, MINI_HAUTEUR );

	//Fond vide
	rectangle( image, zoneMiniCarte, Scalar(245, 245, 245), FILLED );

	//Bordure
	rectangle( image, zoneMiniCarte, Scalar(50, 50, 50), 2 );

	//Texte mini carte
	putText( image, "MINI-CARTE", Point(x + 35, y + 22), FONT_HERSHEY_COMPLEX, 0.5, TEXTE, 1 );

	actualiserMiniCarte( image, env );
}


//Actualisation de la mini carte et position du robot
void AffichageCarte::actualiserMiniCarte( Mat& image, const Environnement& env ) {



}


// Affichage de la carte

int AffichageCarte::afficher2D( const Environnement& env, int tailleCase ) {
    
	const auto& carte = env.getCarte();

	int largeur = carte.getLongueur();
	int hauteur = carte.getHauteur();

	int marge = 30;

	//Marge pour mini map.
	int largeurImage = largeur * tailleCase + 2 * marge + MINI_LARGEUR + 40;

	int hauteurImage = hauteur * tailleCase + 2 * marge;
	
	//Matrice
	Mat image( hauteurImage, largeurImage, CV_8UC3, Scalar(245, 245, 245) );

	Vecteur2 min = carte.getPositionMin();

	//Affichage de la map
	for ( int y = 0; y < hauteur; y++ ) {

		for ( int x = 0; x < largeur; x++ ) {

			Vecteur2 position{ min.x + x, min.y + y };

			TypeCase type = carte.lireCase(position);

			int px = marge + x * tailleCase;
			int py = marge + ( hauteur - 1 - y ) * tailleCase;

			Rect caseRect(
			
				px,
				py,
				
				tailleCase,
				tailleCase
            );

			Scalar couleur =
				( type == TypeCase::MUR ) ? MUR : SOL;

			rectangle( image, caseRect, couleur, FILLED );
			rectangle( image, caseRect, GRILLE, 1 );
		}
	}

	//Robot et victimes
	dessinerElements2D( image, env, tailleCase, marge );

	//Texte de la carte robot sauveteur
	putText( image, "Carte du robot sauveteur", Point(marge, 20), FONT_HERSHEY_COMPLEX, 0.6, TEXTE, 1 );

	//Mini carte vide en haut à droite
	dessinerMiniCarte(image, env);

	//Appel pour affichage
	namedWindow( "Carte 2D", WINDOW_NORMAL );
	imshow( "Carte 2D", image );

	// Code pour réactualiser et fermer la page actuelle
	int touche = waitKey(0);

	destroyWindow( "Carte 2D" );

	return touche;
}