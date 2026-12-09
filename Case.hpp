#ifndef CASE_HPP
#define CASE_HPP
#include <iostream>

enum class TypeCase {
    MUR, PASSAGE, TRESOR, MONSTRE, PIEGE, ENTREE, SORTIE
};

class Case {
public :

    virtual char afficher() = 0;
    virtual ~Case() = default;

    virtual TypeCase getType() = 0;

};



class Mur : public Case {
public :

    char afficher() override; //override pour indiquer que c'est une redéfinition
    TypeCase getType() override;

};


class Passage : public Case {
public :

    char afficher() override;
    TypeCase getType() override;
};


class Tresor : public Case {
private:

    int valeur;

public :

    Tresor(int valeur);

    char afficher() override;

    int getValeur();    //pour pouvoir accéder aux attributs privés

    void setValeur(int nv_valeur);    //pour vider les trésors après les avoir ramassés

    TypeCase getType() override;


};


class Monstre : public Case {
private:

    int pv;

public :

    Monstre(int pv);

    char afficher() override;

    int getPv();

    void setPv(int nv_pv);

    TypeCase getType() override;

};


class Piege : public Case {
private:

    int degats;

public :

    Piege(int degats);

    char afficher() override;

    int getDegats();

    TypeCase getType() override;

};

class Entree: public Case{
public:
    char afficher() override;
    TypeCase getType() override;
};

class Sortie: public Case{
public:
    char afficher() override;
    TypeCase getType()override;
};

//surcharge de opérateurs :
std::ostream& operator<<(std::ostream& os, Case& c);


#endif 