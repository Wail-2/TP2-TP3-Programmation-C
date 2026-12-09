#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NOM_MAX 50
#define VILLE_MAX 30
#define DATE_MAX 25

typedef struct {
    char nom_complet[NOM_MAX];
    char ville[VILLE_MAX];
    float consommation_kwh;
    char date_enregistrement[DATE_MAX];
} Client;

static void lire_chaine(const char *message, char *destination, size_t taille) {
    printf("%s", message);

    if (fgets(destination, (int)taille, stdin) == NULL) {
        fprintf(stderr, "\nErreur de lecture.\n");
        exit(EXIT_FAILURE);
    }

    size_t longueur = strcspn(destination, "\n");
    if (destination[longueur] == '\n') {
        destination[longueur] = '\0';
    } else {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
        }
    }
}

static void mettre_premiere_lettre_en_majuscule(char *texte) {
    if (texte[0] != '\0') {
        texte[0] = (char)toupper((unsigned char)texte[0]);
    }
}

static void enregistrer_date(char *destination, size_t taille) {
    time_t maintenant = time(NULL);
    struct tm *temps_local = localtime(&maintenant);

    if (temps_local == NULL ||
        strftime(destination, taille, "%d/%m/%Y %H:%M:%S", temps_local) == 0) {
        snprintf(destination, taille, "Date indisponible");
    }
}

int main(void) {
    int n;

    printf("=== Systeme de gestion de consommation energetique ===\n");
    printf("Nombre de clients a enregistrer : ");

    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Erreur : le nombre de clients doit etre positif.\n");
        return EXIT_FAILURE;
    }

    int caractere;
    while ((caractere = getchar()) != '\n' && caractere != EOF) {
    }

    Client *clients = malloc((size_t)n * sizeof(*clients));
    if (clients == NULL) {
        fprintf(stderr, "Erreur : allocation memoire impossible.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; ++i) {
        printf("\n--- Client %d ---\n", i + 1);

        lire_chaine("Nom complet : ", clients[i].nom_complet,
                    sizeof(clients[i].nom_complet));
        mettre_premiere_lettre_en_majuscule(clients[i].nom_complet);

        lire_chaine("Ville : ", clients[i].ville, sizeof(clients[i].ville));

        printf("Consommation (kWh) : ");
        if (scanf("%f", &clients[i].consommation_kwh) != 1 ||
            clients[i].consommation_kwh < 0.0f) {
            fprintf(stderr, "Consommation invalide.\n");
            free(clients);
            return EXIT_FAILURE;
        }

        while ((caractere = getchar()) != '\n' && caractere != EOF) {
        }

        enregistrer_date(clients[i].date_enregistrement,
                         sizeof(clients[i].date_enregistrement));
    }

    printf("\n========== BILAN DES CLIENTS ==========\n");
    printf("%-4s | %-25s | %-20s | %-15s | %-19s\n",
           "N", "Nom complet", "Ville", "Consommation", "Date");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; ++i) {
        printf("%-4d | %-25s | %-20s | %-12.2f kWh | %-19s\n",
               i + 1, clients[i].nom_complet, clients[i].ville,
               clients[i].consommation_kwh, clients[i].date_enregistrement);
    }

    free(clients);
    clients = NULL;

    printf("\nMemoire liberee avec succes.\n");
    return EXIT_SUCCESS;
}
