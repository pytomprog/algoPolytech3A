#include "Environnement.hpp"

#include "Robot.hpp"

#include <algorithm>
#include <iostream>
#include <random>
#include <sstream>
#include <vector>

Environnement::Environnement() {
    genererCarte();
    genererVictimes();
}

void Environnement::genererCarte() {
    unsigned int longueur = 7, hauteur = 5;
    m_carte = Grille<TypeCase>(Vecteur2(0, 0), Vecteur2(longueur-1, hauteur-1), TypeCase::MUR);
    m_carte.ecrireCases(Vecteur2(1, 1), Vecteur2(longueur-2, hauteur-2), TypeCase::LIBRE);
    m_carte.ecrireCase(Vecteur2(2, 2), TypeCase::MUR);
    m_carte.ecrireCase(Vecteur2(4, 3), TypeCase::MUR);
}

void Environnement::genererVictimes() {
    m_positionVictimes.emplace(Vecteur2(4, 2));
}

void Environnement::afficherCarte() const {
    std::cout << "Carte de l'environnement :" << std::endl;

    // Récupération de la chaine de caractères de la carte 
    std::ostringstream oss;
    m_carte.afficher(oss);
    std::string carteString = oss.str();

    // Ajout des victimes
    for (auto positionVictime: m_positionVictimes) {
        positionVictime = positionVictime - m_carte.getPositionMin();
        carteString[(2*m_carte.getLongueur()+1)*(m_carte.getHauteur()-1-positionVictime.y) + 2*positionVictime.x] = 'V';
    }

    // Ajout du robot
    if (m_robotPtr) {
        Vecteur2 positionRobotRepereFixe = m_robotDecallage + m_robotPtr->getPosition();
        carteString[(2*m_carte.getLongueur()+1)*(m_carte.getHauteur()-1-positionRobotRepereFixe.y) + 2*positionRobotRepereFixe.x] = 'R';
    }
    
    std::cout << carteString;
}

void Environnement::setRobot(Robot* robotPtr, Vecteur2 positionRobotRepereFixe) {
    m_robotPtr = robotPtr;

    m_robotDecallage = positionRobotRepereFixe - m_robotPtr->getPosition();
}

const Grille<TypeCase>& Environnement::getCarte() const{
	return m_carte;	
}

const std::unordered_set<Vecteur2>& Environnement::getVictimes() const{
	return m_positionVictimes;
}

std::optional <Vecteur2> Environnement::getPositionRobot() const{
		if (!m_robotPtr){
			return std::nullopt;
		}else{
				return m_robotDecallage + m_robotPtr->getPosition();
		}
}

void Environnement::observationsRobot(Grille<TypeCase>& casesProches, std::unordered_set<Vecteur2>& victimesProches) {
    int distanceObservation = 1;
    
    casesProches = Grille<TypeCase>(Vecteur2(-1, -1), Vecteur2(1, 1), TypeCase::INCONNU);
    Vecteur2 centre = m_robotDecallage + m_robotPtr->getPosition();
    for (int dy = -distanceObservation; dy <= distanceObservation; ++dy) {
        for (int dx = -distanceObservation; dx <= distanceObservation; ++dx) {
            casesProches.ecrireCase(Vecteur2(dx, dy), m_carte.lireCase(centre + Vecteur2(dx, dy)));
        }
    }

    victimesProches.clear();
    for (const auto& victime : m_positionVictimes) {
        if (victime.x >= centre.x - distanceObservation &&
            victime.x <= centre.x + distanceObservation &&
            victime.y >= centre.y - distanceObservation &&
            victime.y <= centre.y + distanceObservation)
        {
            victimesProches.insert(victime - m_robotDecallage);
        }
    }
}

bool Environnement::deplacementValide(Vecteur2 positionRobotRepereMobile) const {
    if (!m_robotPtr) {
        return false;
    }

    Vecteur2 position = m_robotDecallage + positionRobotRepereMobile;
    TypeCase type = m_carte.lireCase(position);
    bool caseLibre = (type == TypeCase::LIBRE);
    return caseLibre;
}

// Génération aléatoire de carte

int Environnement::aleatoireLL(int a, int b){
    static std::mt19937 generator{std::random_device{}()};
    std::uniform_int_distribution<int> distribution(a, b);
    int value = distribution(generator);
    return value;
}

std::vector<int> Environnement::genererSalle(){
    std::vector<int> result;
    result.push_back(aleatoireLL(borneMin, borneMax));
    result.push_back(aleatoireLL(borneMin, borneMax));

    return result;
}

std::vector<int> Environnement::genererCouloire(int lP, int hP){
    int nbcouloire = aleatoireLL(0,2);     //0:couloire de droite, 1: couloire du haut, 2:deux couloires
    std::vector<int> result;
    result.push_back(nbcouloire);	//0
    if(nbcouloire == 0){
        int largeur = aleatoireLL(1,2);
        result.push_back(aleatoireLL(4,5));	//1:longueur
        result.push_back(largeur);		//2:hauteur
        result.push_back(aleatoireLL(1, hP-1-largeur));	//3:position; 1 a hP-1-largeur pour ignorer le mur du bas ainsi que le mur du haut et la case avant celui-ci au cas ou le couloire est une largeur de 2
    }else if(nbcouloire == 1){
        int largeur = aleatoireLL(1,2);
        result.push_back(largeur);		//1:longueur
        result.push_back(aleatoireLL(4,5));	//2:hauteur
        result.push_back(aleatoireLL(1,lP-1-largeur));	//3:position
    }else{
        int largeurD = aleatoireLL(1,2);
        int largeurH = aleatoireLL(1,2);
        result.push_back(aleatoireLL(4,5));	//1:longueur de droite
        result.push_back(largeurD);	//2:hauteur de droite
        result.push_back(aleatoireLL(1,hP-1-largeurD));	//3:position de droite
        result.push_back(largeurH);	//4:longueur du haut
        result.push_back(aleatoireLL(4,5));	//5:hauteur du haut
        result.push_back(aleatoireLL(1,lP-1-largeurH));	//6:position du haut
    }
    return result;
}

void Environnement::genererRandomCarte(std::optional<int> nbSalle, std::optional<int> nbVictime){
    if(!nbSalle.has_value()){
        nbSalle = aleatoireLL(2, 5);
    }
    if(!nbVictime.has_value()){
        nbVictime = aleatoireLL(3, 10);
    }
    int v = nbVictime.value();

    // Dictionnaire des salles/couloires //
    std::vector<std::vector<int>> Salles;	//{x,y,largeur,hauteur,droitPris, hautPris}
    std::vector<std::vector<int>> Couloires;	//{x,y,largeur,hauteur}
    std::vector<int> coord = genererSalle();
    Salles.push_back({0, 0, coord[0], coord[1], 0, 0});

    // Revoie true si les rectangles A et B se superpose
    auto chevauche = [](const std::vector<int>& A, const std::vector<int>& B){
	return A[0]<B[0] + B[2] && B[0] < A[0] + A[2] && A[1] < B[1] + B[3] && B[1] < A[1] + A[3];
    };

    // Construction des branches de la map
    const int largeurMax = 150, hauteurMax = 150;
    int essais = 0;
    while(static_cast<int>(Salles.size()) < nbSalle.value() && essais < 100){
	essais++;
	int i = aleatoireLL(0, static_cast<int>(Salles.size()) - 1);	//Salle "parente"
	int dir = aleatoireLL(0, 1);		//0:droite, 1:haut
	if(Salles[i][4 + dir] == 1) continue;	//coté deja pris

	int px = Salles[i][0], py = Salles[i][1];
	int pl = Salles[i][2], ph = Salles[i][3];

	coord = genererSalle();
	int longueur = aleatoireLL(4, 5);
	int ep = aleatoireLL(1, 2);

	std::vector<int> fille, couloir;
	if(dir==0){
	    int pos = aleatoireLL(1, ph-1-ep);
	    int decal = aleatoireLL(1, coord[1]-1-ep);
	    fille = {px + pl + longueur -2, py + pos - decal, coord[0], coord[1], 0, 0};
	    couloir = {px + pl - 1, py + pos, longueur, ep};
	}
	else{
	    int pos = aleatoireLL(1, pl-1-ep);
	    int decal = aleatoireLL(1, coord[0]-1-ep);
	    fille = {px + pos - decal, py + ph + longueur - 2, coord[0], coord[1], 0, 0};
	    couloir = {px + pos, py + ph - 1, ep, longueur};
	}

	bool collision = fille[0] < 0 || fille[1] < 0 || fille[0] + fille[2] > largeurMax || fille[1] + fille[3] > hauteurMax;
	for(int s = 0; s < static_cast<int>(Salles.size());s++){
	    if(chevauche(fille, Salles[s])) collision = true;
	    if(s!=i && chevauche(couloir, Salles[s])) collision = true;
	}
	for(const auto& c: Couloires){
	    if(chevauche(fille, c) || chevauche(couloir, c)) collision = true;
	}
	if(collision) continue;		//ebouclage pour changer de salle

	Salles[i][4+dir] = 1;
	Salles.push_back(fille);
	Couloires.push_back(couloir);
    }

    int L = 0, H = 0;
    for(const auto& s : Salles){
	L = std::max(L, s[0] + s[2]);
	H = std::max(H, s[1] + s[3]);
    }
    m_carte = Grille<TypeCase>(Vecteur2(0, 0), Vecteur2(L - 1, H - 1), TypeCase::MUR);

    //Salles
    for(const auto& s: Salles){
	for(int Y = s[1] + 1; Y < s[1] + s[3] - 1; Y++){
	    for(int X = s[0] + 1; X < s[0] + s[2] - 1; X++){
		m_carte.ecrireCase(Vecteur2(X, Y), TypeCase::LIBRE);
	    }
	}
    }
    //Couloires
    for(const auto& c : Couloires){
	for(int Y = c[1]; Y < c[1] + c[3]; Y++){
	    for(int X = c[0]; X < c[0] + c[2]; X++){
		m_carte.ecrireCase(Vecteur2(X, Y), TypeCase::LIBRE);
	    }
	}
    }

    // Les victimes de la carte précédente ne sont plus valables : on en replace v sur des cases libres.
    // La case (1,1) est évitée : c'est là que le robot démarre (voir main.cpp).
    std::vector<Vecteur2> casesLibres;
    for(int Y = 0; Y < H; Y++){
        for(int X = 0; X < L; X++){
            if((X != 1 || Y != 1) && m_carte.lireCase(Vecteur2(X,Y)) == TypeCase::LIBRE){
                casesLibres.push_back(Vecteur2(X,Y));
            }
        }
    }
    m_positionVictimes.clear();
    for(int i = 0; i < v && !casesLibres.empty(); i++){
        int choix = aleatoireLL(0, static_cast<int>(casesLibres.size()) - 1);
        m_positionVictimes.insert(casesLibres[choix]);
        casesLibres.erase(casesLibres.begin() + choix);
    }
}
