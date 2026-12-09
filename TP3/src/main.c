#include "etudiant.h"

int main(void) {
    Etudiant etudiants[2] = {
        {1, "Ahmed", {15.0, 14.5, 16.0, 13.5}},
        {2, "Sara",  {17.0, 16.5, 18.0, 15.5}}
    };

    for (int i = 0; i < 2; ++i) {
        afficher_etudiant(&etudiants[i]);
    }

    return 0;
}
