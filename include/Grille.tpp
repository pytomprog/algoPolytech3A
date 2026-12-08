template <Affichable T>
Grille<T>::Grille() {}

template <Affichable T>
Grille<T>::Grille(Vecteur2 positionMin, Vecteur2 positionMax, T valeurParDefaut, int marge) {
    m_positionMin = positionMin;
    m_positionMax = positionMax;
    m_taille = positionMax - positionMin + Vecteur2(1, 1);
    m_valeurParDefaut = valeurParDefaut;
    m_marge = marge;

    m_contenu.resize(m_taille.y);
    for (size_t y = 0; y<m_taille.y; y++){
        m_contenu[y] = std::vector<T>(m_taille.x, valeurParDefaut);
    }
}

template <Affichable T>
void Grille<T>::afficher(std::ostream& os, std::function<std::string(T)> displayFunc) const {
    for (size_t yPlusUn = m_taille.y; yPlusUn > 0; yPlusUn--){
        for (size_t x = 0; x < m_taille.x; x++)  {
            if (displayFunc) {
                os << displayFunc(m_contenu[yPlusUn-1][x]) << " ";
            } else {
                os << m_contenu[yPlusUn-1][x] << " ";
            }
        }
        os << std::endl;
    }
}

template <Affichable T>
Vecteur2 Grille<T>::getPositionMin() const {
    return m_positionMin;
}

template <Affichable T>
Vecteur2 Grille<T>::getPositionMax() const {
    return m_positionMax;
}

template <Affichable T>
Vecteur2 Grille<T>::getTaille() const {
    return m_taille;
}

template <Affichable T>
unsigned int Grille<T>::getLongueur() const {
    return m_taille.x;
}

template <Affichable T>
unsigned int Grille<T>::getHauteur() const {
    return m_taille.y;
}

template <Affichable T>
T Grille<T>::lireCase(Vecteur2 position) const {
    if (position.x > m_positionMax.x || position.x < m_positionMin.x  || position.y > m_positionMax.y || position.y < m_positionMin.y)
        return m_valeurParDefaut;

    return m_contenu[position.y - m_positionMin.y][position.x - m_positionMin.x];
}

template <Affichable T>
void Grille<T>::ecrireCase(Vecteur2 position, T nouvelleValeur) {
    if (position.x + m_marge > m_positionMax.x || position.x - m_marge < m_positionMin.x  || position.y + m_marge > m_positionMax.y || position.y - m_marge < m_positionMin.y)
        agrandir(
            Vecteur2(
                std::min(m_positionMin.x, position.x - m_marge),
                std::min(m_positionMin.y, position.y - m_marge)
            ),
            Vecteur2(
                std::max(m_positionMax.x, position.x + m_marge),
                std::max(m_positionMax.y, position.y + m_marge)
            )
        );

    m_contenu[position.y - m_positionMin.y][position.x - m_positionMin.x] = nouvelleValeur;
}

template <Affichable T>
void Grille<T>::ecrireCases(Vecteur2 position1, Vecteur2 position2, T nouvelleValeur) {
    if (position1.x > position2.x || position1.y > position2.y) {
        throw std::invalid_argument("postion1 doit être en bas à droite par rapport à position 2");
    }

    if (position2.x + m_marge > m_positionMax.x || position1.x - m_marge < m_positionMin.x  || position2.y + m_marge > m_positionMax.y || position1.y - m_marge < m_positionMin.y)
        agrandir(
            Vecteur2(
                std::min(m_positionMin.x, position1.x - m_marge),
                std::min(m_positionMin.y, position1.y - m_marge)
            ),
            Vecteur2(
                std::max(m_positionMax.x, position2.x + m_marge),
                std::max(m_positionMax.y, position2.y + m_marge)
            )
        );
    

    for (auto iterateurY = m_contenu.begin() + (position1.y - m_positionMin.y); iterateurY != m_contenu.end() + (position2.y - m_positionMax.y); iterateurY++) {
        std::fill(iterateurY->begin() + (position1.x - m_positionMin.x), iterateurY->end() + (position2.x - m_positionMax.x), nouvelleValeur);
    }
}

template <Affichable T>
void Grille<T>::agrandir(Vecteur2 nouvellePositionMin, Vecteur2 nouvellePositionMax) {
    if (nouvellePositionMin.x > m_positionMin.x || nouvellePositionMin.y > m_positionMin.y || nouvellePositionMax.x < m_positionMax.x || nouvellePositionMax.y < m_positionMax.y) {
        throw std::invalid_argument("Les arguments donnés ne permettent pas un redimensionnement valide");
    }

    Vecteur2 nouvelleTaille = nouvellePositionMax - nouvellePositionMin + Vecteur2(1, 1);
    Vecteur2 decallagePositionMin = m_positionMin - nouvellePositionMin;

    std::vector<std::vector<T>> nouveauContenu;
    nouveauContenu.resize(nouvelleTaille.y);
    for (size_t y = 0; y<nouvelleTaille.y; y++){
        nouveauContenu[y] = std::vector<T>(nouvelleTaille.x, m_valeurParDefaut);
    }

    for (auto iterateurY = m_contenu.begin(); iterateurY != m_contenu.end(); iterateurY++) {
        std::copy(iterateurY->begin(), iterateurY->end(), (nouveauContenu.begin()+decallagePositionMin.y+std::distance(m_contenu.begin(), iterateurY))->begin()+decallagePositionMin.x);
    }

    m_contenu = std::move(nouveauContenu);
    m_positionMin = nouvellePositionMin;
    m_positionMax = nouvellePositionMax;
    m_taille = nouvelleTaille;
}
