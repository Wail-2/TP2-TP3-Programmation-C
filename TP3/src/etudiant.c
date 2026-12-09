#include <stdio.h>

#include "etudiant.h"
#include "stats.h"

void afficher_etudiant(const Etudiant *etudiant) {
    if (etudiant == NULL) {
        return;
    }

    double moyenne = calculer_moyenne(etudiant->notes, NB_NOTES_MAX);

    printf("\n----------------------------------------\n");
    printf("Identifiant : %d\n", etudiant->id);
    printf("Nom         : %s\n", etudiant->nom);
    printf("Notes       : ");

    for (int i = 0; i < NB_NOTES_MAX; ++i) {
        printf("%.2f%s", etudiant->notes[i],
               (i == NB_NOTES_MAX - 1) ? "\n" : " | ");
    }

    printf("Moyenne     : %.2f/20\n", moyenne);
    printf("Mention     : %s\n", determiner_mention(moyenne));
    printf("----------------------------------------\n");
}
