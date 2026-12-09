#ifndef AVENTURIER_HPP
#define AVENTURIER_HPP

#include "Case.hpp"


class Aventurier {
private :
    int x;
    int y;
    int pv;
    int tresor;

public :

    Aventurier(int x, int y);

    void deplacer(int nx, int ny);

    void resoudreCase(Case* c);

    bool estVivant();

    void afficherStatut();
    int getX();//getters pour le main
    int getY();

};







#endif