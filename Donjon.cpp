#include "Donjon.hpp"
#include "CaseFactory.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <iterator> //pour size
#include <queue>
#include <vector>
#include <utility>
using namespace std;

//srand(time(NULL)); AMETTRE DANS MAIN

void Donjon::generer(int hauteur, int largeur){
    initialiserGrille(hauteur, largeur);
    placerElements();
}

//getters pour la main
Case* Donjon::getCase(int x, int y){
    return grille[x][y];
}




//////////////////////
void Donjon::genererLabyrinthe(int x, int y){
    delete grille[x][y];
    grille[x][y] = CaseFactory::creerCase(TypeCase::PASSAGE);
    string directions[4] = {"NORD", "SUD", "EST", "OUEST"};

    for (int i = 0; i< 4; i++){ //on a 4 directions
        int j = rand() % 4; //nb aléatoire entre 0 et3 comme l'indice du tableau
        string memoire = directions[i];
        directions[i] = directions[j];
        directions[j] = memoire; //on écahneg les noms 
    }

    for (int i = 0; i < 4; i++) {
        int nx = x; //case situé 2cses plus loin
        int ny = y;

        if (directions[i] == "NORD") {
            nx = x - 2;
        }

        else if (directions[i] == "SUD") {
            nx = x + 2;
        }

        else if (directions[i] == "EST") {
            ny = y + 2;
        }

        else if (directions[i] == "OUEST") {
            ny = y - 2;
        }

        if (nx > 0 && nx < grille.size() - 1 && ny > 0 && ny < grille[0].size() - 1 &&
            grille[nx][ny]->getType() ==TypeCase::MUR) {
            int murX = (x + nx) / 2;//mur entre les 2cases (courante et suivante)
            int murY = (y + ny) / 2;
            delete grille[murX][murY];
            grille[murX][murY] = CaseFactory::creerCase(TypeCase::PASSAGE);
            delete grille[nx][ny];
            grille[nx][ny] = CaseFactory::creerCase(TypeCase::PASSAGE);
            genererLabyrinthe(nx, ny);
        }

    }
}

void Donjon::initialiserGrille(int hauteur, int largeur){
    grille.resize(hauteur, vector<Case*>(largeur));//creation de al grille
    for(int i = 0; i < hauteur; i++){
        for(int j = 0; j < largeur; j++){
            grille[i][j] = CaseFactory::creerCase(TypeCase::MUR);
        }
    }
    genererLabyrinthe(1, 1);
    // entrée
    delete grille[0][0];
    grille[0][0] = CaseFactory::creerCase(TypeCase::ENTREE);
    delete grille[1][0];
    grille[1][0] = CaseFactory::creerCase(TypeCase::PASSAGE);
    delete grille[1][1];
    grille[1][1] = CaseFactory::creerCase(TypeCase::PASSAGE);

    // sortie
    delete grille[hauteur-1][largeur-1];
    grille[hauteur-1][largeur-1] = CaseFactory::creerCase(TypeCase::SORTIE);
    delete grille[hauteur-2][largeur-1];
    grille[hauteur-2][largeur-1] = CaseFactory::creerCase(TypeCase::PASSAGE);
    delete grille[hauteur-2][largeur-2];
    grille[hauteur-2][largeur-2] = CaseFactory::creerCase(TypeCase::PASSAGE);
    //sinon les cases reiqsuqe s de pas etre connéctées 
}

void Donjon::placerElements(){
    for(int i=0; i< grille.size(); i++){ //lignes
        for(int j=0; j<grille[0].size(); j++){// colonnes
            if (grille[i][j]->getType() == TypeCase::PASSAGE){
                int r = rand()%100;
                if (r<5){
                    delete grille[i][j];
                    grille[i][j] = CaseFactory::creerCase(TypeCase::TRESOR);
                
                }
                else if (r<10){
                    delete grille[i][j];
                    grille[i][j] = CaseFactory::creerCase(TypeCase::MONSTRE);
                }
                else if (r<13){
                    delete grille[i][j];
                    grille[i][j] = CaseFactory::creerCase(TypeCase::PIEGE);
                }
                
            }
        }
    }
}

vector<pair<int, int>> Donjon::trouverChemin(pair<int, int> depart, pair<int, int> arrivee){
    int hauteur = grille.size();
    int largeur = grille[0].size();

    //FIFO: premier entre prem sorti
    queue<pair<int, int>> file_dattente; //liste des cases à explorer

    //grille bool de la meme taille que le donjon
    // visite dit si on est déjà passé par une case
    vector<vector<bool>> visite(hauteur, vector<bool>(largeur, false));

    //parent : tab 2D de positions : pour chaque case, on garde de là où on vient
    // ça permet de reconstrtuire le chemin à l'envers
    vector<vector<pair<int, int>>> parent(hauteur,vector<pair<int, int>>(largeur, {-1, -1}));

    file_dattente.push(depart);
    visite[depart.first][depart.second]=true;

    while(!file_dattente.empty() ){ //tant que file_dattente pas vide :
        pair<int, int> case_courante = file_dattente.front(); //la coordonéele la case su laquelle one est est le premier de la file: on le reccup
        file_dattente.pop(); //et donc près on enlève cet elemnt de la file puise on a visité cette case.


        if (case_courante == arrivee){
            return reconstruireChemin(parent, depart, arrivee);
        } 
        //on verifie les conditions sur les 4 voisins:
        pair<int, int> gauche = {case_courante.first, case_courante.second - 1}; //coord case au gauche
        pair<int, int> droite = {case_courante.first, case_courante.second + 1};//a droite
        pair<int, int> haut   = {case_courante.first - 1, case_courante.second};//au dessus
        pair<int, int> bas    = {case_courante.first + 1, case_courante.second};//en dessous

        vector<pair<int, int>> voisins = {haut, bas, gauche, droite};

        for (int i = 0; i < voisins.size(); i++) {
            pair<int, int> v = voisins[i];
            int vx = v.first;
            int vy = v.second;
            if (vx >= 0 && vx < hauteur && vy >= 0 && vy < largeur &&
                visite[vx][vy] == false && grille[vx][vy]->getType() != TypeCase::MUR) {
                visite[vx][vy] = true;
                parent[vx][vy] = case_courante;
                file_dattente.push(v);
            }
        }
    }
    return {};
}

vector<pair<int,int>> Donjon::reconstruireChemin(vector<vector<pair<int,int>>>& parent, pair<int,int> depart, pair<int,int> arrivee){
    vector<pair<int,int>> chemin = {};
    pair<int,int> courant = arrivee;

    while(courant != depart){
        chemin.insert(chemin.begin(), courant);
        courant = parent[courant.first][courant.second];
    }
    chemin.insert(chemin.begin(), depart);
    return chemin;
}

void Donjon::afficher(int xAventurier, int yAventurier){
    for(int i = 0; i < grille.size(); i++){
        for(int j = 0; j < grille[0].size(); j++){

            bool estDansChemin = false;

            for(int k = 0; k < cheminAffiche.size(); k++){
                if(cheminAffiche[k].first == i && cheminAffiche[k].second == j){
                    estDansChemin = true;
                }
            }

            if(i == xAventurier && j == yAventurier){
                cout << "@ ";
            }
            else if(estDansChemin && grille[i][j]->getType() == TypeCase::PASSAGE){
                cout << ". ";
            }
            else{
                cout << *grille[i][j] << " ";
            }
        }

        cout << endl;
    }
}

// si le monstre meurt on vire le M
void Donjon::remplacerCase(int x, int y, TypeCase type){
    delete grille[x][y];
    grille[x][y] = CaseFactory::creerCase(type);
}

//destructeur
Donjon::~Donjon() {
    for (int i = 0; i < grille.size(); i++) {
        for (int j = 0; j < grille[i].size(); j++) {
            delete grille[i][j];
            grille[i][j] = nullptr;
        }
    }
}


void Donjon::definirCheminAffiche(vector<pair<int,int>> chemin){
    cheminAffiche = chemin;
}

//virer les points du chemin sur lequels on est déja avncé 
void Donjon::supprimerCheminParcouru(int xAventurier, int yAventurier){
    int position = -1;

    for(int i = 0; i < cheminAffiche.size(); i++){
        if(cheminAffiche[i].first == xAventurier && cheminAffiche[i].second == yAventurier){
            position = i;
        }
    }

    if(position != -1){
        cheminAffiche.erase(cheminAffiche.begin(), cheminAffiche.begin() + position + 1);
    }
}