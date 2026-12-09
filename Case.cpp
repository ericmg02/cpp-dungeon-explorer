#include "Case.hpp"
#include "CaseFactory.hpp"


//MUR
char Mur::afficher() {
    return '#';
}

TypeCase Mur::getType() {
    return TypeCase::MUR;
}




//PASSAGE
char Passage::afficher() {
    return ' ';
}

TypeCase Passage::getType() {
    return TypeCase::PASSAGE;
}




//TRESOR
Tresor::Tresor(int v) : valeur(v) {}

char Tresor::afficher() {
    return '+';
}

int Tresor::getValeur() {
    return valeur;
}

void Tresor::setValeur(int nv_valeur) {
    valeur = nv_valeur;
}

TypeCase Tresor::getType() {
    return TypeCase::TRESOR;
}




//MONSTRE
Monstre::Monstre(int pv) : pv(pv) {}

char Monstre::afficher() {
    return 'M';
}

int Monstre::getPv() {
    return pv;
}

void Monstre::setPv(int nv_pv){     //pour le bonus de combats 
    pv = nv_pv;
}

TypeCase Monstre::getType(){
    return TypeCase::MONSTRE;
}




//PIEGE
Piege::Piege(int deg) : degats(deg) {}

char Piege::afficher() {
    return 'T';
}

int Piege::getDegats() {
    return degats;
}

TypeCase Piege::getType() {
    return TypeCase::PIEGE;
}

//ENTREE
char Entree::afficher(){
    return 'E';
}
TypeCase Entree::getType(){
    return TypeCase::ENTREE;
}

//SORTIE
char Sortie::afficher(){
    return 'S';
}
TypeCase Sortie::getType(){
    return TypeCase::SORTIE;
}

//surcharge (comme c'est demandé dabs le sujet)
std::ostream& operator<<(std::ostream& os, Case& c) {
    os << c.afficher();
    return os;
}