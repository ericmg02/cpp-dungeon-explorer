#ifndef DONJON_HPP
#define DONJON_HPP
#include "Case.hpp"
#include "CaseFactory.hpp"
#include <vector>
#include <iostream>
#include <utility>
using namespace std;

class Donjon{
//atributs
private:
    vector<vector<Case*>> grille;
    vector<pair<int,int>> cheminAffiche;
    void genererLabyrinthe(int x, int y);
    void initialiserGrille(int hauteur, int largeur);
    void placerElements();
    vector<pair<int,int>> reconstruireChemin(vector<vector<pair<int,int>>>& parent,pair<int,int> depart, pair<int,int> arrivee);

//methodes
public:

    Donjon(){};//constructeur par defaut
    ~Donjon();
    void generer(int hauteur, int largeur);
    void afficher(int xAventurier, int yAventurier); //avec les getteurs pour afficher sur la map la position
    vector<pair<int, int>> trouverChemin(pair<int, int> depart, pair<int, int> arrivee);

    //gettters pour le main
    Case* getCase(int x, int y);
    void remplacerCase(int x, int y, TypeCase type);
    //pour afficher le chemin
    void definirCheminAffiche(vector<pair<int,int>> chemin); //pour affciher le chemijn .
    void supprimerCheminParcouru(int xAventurier, int yAventurier);//pour supprimer les points quand on a avancé dessus 
};



#endif