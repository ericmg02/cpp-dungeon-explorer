#include "Donjon.hpp"
#include "Aventurier.hpp"
#include "Case.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <utility>
#include <string>
using namespace std;

int main(){
    srand(time(NULL)); //pour avoir un donjon diffréent à chaque lancement

    int hauteur = 21;
    int largeur = 21;

    Donjon donjon;
    donjon.generer(hauteur, largeur);

    Aventurier aventurier(0, 0); //on commence à l'entrée

    string choix;

    while(aventurier.estVivant()){
        cout << endl;
        donjon.afficher(aventurier.getX(), aventurier.getY());
        cout << endl;

        aventurier.afficherStatut();

        cout << endl;
        cout << "Commandes : z = haut, s = bas, q = gauche, d = droite, p = afficher chemin" << endl;
        cout << "Votre choix : ";
        cin >> choix;

        int nx = aventurier.getX();
        int ny = aventurier.getY();

        if(choix == "z"){
            nx = nx - 1;
        }
        else if(choix == "s"){
            nx = nx + 1;
        }
        else if(choix == "q"){
            ny = ny - 1;
        }
        else if(choix == "d"){
            ny = ny + 1;
        }
        else if(choix == "p"){
            pair<int,int> depart = {aventurier.getX(), aventurier.getY()};
            pair<int,int> arrivee = {hauteur - 1, largeur - 1};

            vector<pair<int,int>> chemin = donjon.trouverChemin(depart, arrivee);

            donjon.definirCheminAffiche(chemin);

            continue;
        }
        else{
            cout << "Commande inconnue" << endl;
            continue;
        }

        if(nx < 0 || nx >= hauteur || ny < 0 || ny >= largeur){
            cout << "Impossible, tu sors du donjon" << endl;
            continue;
        }

        Case* case_suivante = donjon.getCase(nx, ny);

        if(case_suivante->getType() == TypeCase::MUR){
            cout << "Impossible, y' a un mur" << endl;
            continue;
        }

        TypeCase type_case = case_suivante->getType();
        aventurier.deplacer(nx, ny);
        donjon.supprimerCheminParcouru(aventurier.getX(), aventurier.getY());
        aventurier.resoudreCase(case_suivante);

        if(type_case == TypeCase::SORTIE){
            cout << endl;
            cout << "Bravo, vous avez gagné !" << endl;
            break;
        }

        if(type_case == TypeCase::TRESOR){
            donjon.remplacerCase(nx, ny, TypeCase::PASSAGE);
        }

        if(type_case == TypeCase::MONSTRE){
            Monstre* monstre = dynamic_cast<Monstre*>(case_suivante);
            if(monstre != nullptr && monstre->getPv() <= 0){
                donjon.remplacerCase(nx, ny, TypeCase::PASSAGE);
            }
        }
    }

    if(!aventurier.estVivant()){
        cout << endl;
        cout << "Vous etes mort" << endl;
    }

    return 0;
}