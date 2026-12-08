#ifndef VECTEUR2_HPP
#define VECTEUR2_HPP

#include <functional>

struct Vecteur2 {
    int x;
    int y;

    auto operator<=>(const Vecteur2&) const = default;

    Vecteur2 operator+(const Vecteur2& autreVecteur) const {
        return Vecteur2(x + autreVecteur.x, y + autreVecteur.y);
    }

    Vecteur2 operator-(const Vecteur2& autreVecteur) const {
        return Vecteur2(x - autreVecteur.x, y - autreVecteur.y);
    }
};

template <>
struct std::hash<Vecteur2> {
    std::size_t operator()(const Vecteur2& vec) const{
        std::size_t h1 = std::hash<int>()(vec.x);
        std::size_t h2 = std::hash<int>()(vec.y);
        // https://stackoverflow.com/questions/4948780/magic-number-in-boosthash-combine
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

#endif //VECTEUR2_HPP
