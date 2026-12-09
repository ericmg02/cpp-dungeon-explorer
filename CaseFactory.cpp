#include "CaseFactory.hpp"
#include "Case.hpp"



//CaseFactory
Case *CaseFactory::creerCase(TypeCase c){
    if (c == TypeCase::MUR) {
            return new Mur();
        }
        else if (c == TypeCase::ENTREE) {
            return new Entree();
        }
        else if (c == TypeCase::SORTIE) {
            return new Sortie();
        }
        else if (c == TypeCase::PASSAGE) {
            return new Passage();

        }
        else if (c == TypeCase::TRESOR) {
            return new Tresor(rand()%10+25);    //la valeur du trésor est entre 25 et 35

        }
        else if (c == TypeCase::MONSTRE) {
            return new Monstre(rand()%20+25);   //les pv du monstre sont entre 25 et 45

        }else if (c == TypeCase::PIEGE) {
            return new Piege(rand()%15+10);     //les dégats infligés sont entre 10 et 25

        }
        else { //le type passé n'existe pas
            return nullptr;
        }

}