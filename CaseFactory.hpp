#ifndef CASEFACTORY_HPP
#define CASEFACTORY_HPP

#include "Case.hpp" //on en a besoin car creerCase retourne Case*
#include <cstdlib> //pour la fonction rand



    
class CaseFactory {
public :
    static Case* creerCase(TypeCase c); //on initialise les valeurs des attributs aussi


};



#endif