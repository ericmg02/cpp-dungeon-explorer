#include "Aventurier.hpp"
#include "CaseFactory.hpp"
#include <iostream>
#include <cstdlib> 

using namespace std;



Aventurier::Aventurier(int x, int y) : x(x), y(y), pv(100), tresor(0) {}

void Aventurier::deplacer(int nx, int ny) {
    x = nx;
    y = ny;
}

void Aventurier::resoudreCase(Case* c){
    if (c->getType() == TypeCase::TRESOR){
        Tresor* t = static_cast<Tresor*>(c);    //cast en trésor pour pouvoir accéder à sa valeur
        tresor += t->getValeur();
        t->setValeur(0);
    }
    else if (c->getType() == TypeCase::PIEGE) {
        Piege* p = static_cast<Piege*>(c);     //cast en piège pour pouvoir accéder aux dégats
        pv-= p->getDegats();
    }
    else if (c->getType() == TypeCase::MONSTRE){
        Monstre* m = static_cast<Monstre*>(c);
        int pvM = m->getPv();

        if (pvM > 0) {
            char choix;
            cout << "\nRENCONTRE AVEC UN MONSTRE (" << pvM << " PV)" << endl;
            cout << "Se (B)attre ou (F)uir ? ";
            cin >> choix;

            if (choix == 'b' || choix == 'B') {
                int scenario = rand() % 3; //proba aléatoire pour les scénarios

                if (scenario == 0) {
                    //le monstre meurt sans infliger de dégâts
                    cout << "Vous battez le monstre sans perdre de vie." << endl;
                    m->setPv(0);
                } 
                else if (scenario == 1) {
                    //le monstre meurt en infligeant la moitié de sa vie en dégâts
                    int degats = pvM / 2;
                    cout << "Vous battez le monstre mais il vous blesse (-" << degats << " PV)." << endl;
                    pv -= degats;
                    m->setPv(0);
                } 
                else {
                    //le monstre survit avec la moitié de sa vie et inflige la moitié de sa vie en dégâts
                    int degats = pvM / 2;
                    cout << "Vous ne battez pas le monstre et il vous blesse (-" << degats << " PV)." << endl;
                    pv -= degats;
                    m->setPv(pvM / 2);
                }
            } 
            else {
                cout << "Vous prenez la fuite, mais le monstre vous blesse quand même (-10 PV)." << endl;
                pv -= 10;
            }
        }

    }
}

bool Aventurier::estVivant(){
    return (pv>0);
}

void Aventurier::afficherStatut(){
    cout<<"STATUT : "<<endl;
    cout<<"Position : ("<<x<<", "<<y<<")"<<endl;
    cout<<"Pv : "<<pv<<endl;
    cout<<"Trésors : "<<tresor<<endl;

}

//getters pour la main 
int Aventurier::getX(){
    return x;
}

int Aventurier::getY(){
    return y;
}
