// Sujet no 3
// 3 fonctions/fonctionnalités à tester
// 2 fonctions/fonctionnalités à expliquer en utilisant des schémas

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include "liste.h"


#define MAX_COMPUTERS 100
#define MAX_NAME_LENGTH 10

typedef struct {
    char comp1[MAX_NAME_LENGTH];
    char comp2[MAX_NAME_LENGTH];
} Connection;

// FN A TESTER
bool areConnected(Connection* connections, int numConnections, const char* comp1, const char* comp2) {
    for (int i = 0; i < numConnections; i++) { //parcours tte les co du tab
        if ((strcmp(connections[i].comp1, comp1) == 0 && strcmp(connections[i].comp2, comp2) == 0) ||
            (strcmp(connections[i].comp1, comp2) == 0 && strcmp(connections[i].comp2, comp1) == 0)) {
            return true;
        }
    }
    return false;
}

// FN A TESTER
// FN A DECRIRE SOUS FORME DE SCHEMA
int findUniqueComputers(Connection* connections, int numConnections, char computers[][MAX_NAME_LENGTH]) {
    int count = 0;
    bool found; // bool, si on a deja vu l'ordi ou non

    for (int i = 0; i < numConnections; i++){// parcours chaque connexion
        found = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(computers[j], connections[i].comp1) == 0){
                found = true;
                break;
            }
        }
        if (!found){
            strcpy(computers[count], connections[i].comp1);
            count++;
        }

        found = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(computers[j], connections[i].comp2) == 0){
                found = true;
                break;
            }
        }
        if (!found) {
            strcpy(computers[count], connections[i].comp2);
            count++;
        }
    }

    return count;
}


// NOUVEAU MINI-JEU : Devine le plus sociable parmi 3 ordis
void devine_plus_sociable(Connection* connections, int numConnections) {
    char computers[MAX_COMPUTERS][MAX_NAME_LENGTH];
    int numComputers = findUniqueComputers(connections, numConnections, computers);

    char input1[MAX_NAME_LENGTH], input2[MAX_NAME_LENGTH], input3[MAX_NAME_LENGTH];

    // Boucle jusqu'à ce que les 3 noms soient valides
    while (1) {
        printf("\nOrdinateurs disponibles :\n");
        for (int i = 0; i < numComputers; i++) {
            printf("%s ", computers[i]);
        }
        printf("\n\nEntrez trois noms d’ordinateurs (séparés par des espaces) : ");
        scanf("%s %s %s", input1, input2, input3);

        // Vérifie leur validité
        bool valid1 = false, valid2 = false, valid3 = false;
        for (int i = 0; i < numComputers; i++) {
            if (strcmp(computers[i], input1) == 0) valid1 = true;
            if (strcmp(computers[i], input2) == 0) valid2 = true;
            if (strcmp(computers[i], input3) == 0) valid3 = true;
        }

        if (valid1 && valid2 && valid3) break;

        printf("\033[0;31mNom incorrect. Veuillez réessayer.\033[0m \n");
    }

    // Compte les connexions pour chacun
    int count1 = 0, count2 = 0, count3 = 0;
    for (int i = 0; i < numConnections; i++) {
        if (strcmp(connections[i].comp1, input1) == 0 || strcmp(connections[i].comp2, input1) == 0) count1++;
        if (strcmp(connections[i].comp1, input2) == 0 || strcmp(connections[i].comp2, input2) == 0) count2++;
        if (strcmp(connections[i].comp1, input3) == 0 || strcmp(connections[i].comp2, input3) == 0) count3++;
    }

    printf("À votre avis, lequel est le plus sociable ? Tapez son nom : ");
    char guess[MAX_NAME_LENGTH];
    scanf("%s", guess);
    printf("\n");

    // Détermine le vrai gagnant
    char* winner = input1;
    int max = count1;
    if (count2 > max) { winner = input2; max = count2; }
    if (count3 > max) { winner = input3; max = count3; }

    if (strcmp(guess, winner) == 0) {
        printf("\033[0;32mBravo ! '%s' est bien le plus sociable avec %d connexions.\033[0m \n", guess, max);
    } else {
        printf("\033[0;31mFaux ! Le plus sociable était '%s' avec %d connexions.\033[0m  \n", winner, max);
    }

}



int main() {
    // 1 DEBUT DE FONCTIONNALITE A TESTER
    // 2 DEBUT DE FONCTIONNALITE A DECRIRE SOUS FORME DE SCHEMA
    Connection connections[] = {
        {"kh", "tc"}, {"qp", "kh"}, {"de", "cg"}, {"ka", "co"}, {"yn", "aq"},
        {"qp", "ub"}, {"cg", "tb"}, {"vc", "aq"}, {"tb", "ka"}, {"wh", "tc"},
        {"yn", "cg"}, {"kh", "ub"}, {"ta", "co"}, {"de", "co"}, {"tc", "td"},
        {"tb", "wq"}, {"wh", "td"}, {"ta", "ka"}, {"td", "qp"}, {"aq", "cg"},
        {"wq", "ub"}, {"ub", "vc"}, {"de", "ta"}, {"wq", "aq"}, {"wq", "vc"},
        {"wh", "yn"}, {"ka", "de"}, {"kh", "ta"}, {"co", "tc"}, {"wh", "qp"},
        {"tb", "vc"}, {"td", "yn"}
    };

    int numConnections = sizeof(connections) / sizeof(connections[0]); //calcul du nb de connexions


    char computers[MAX_COMPUTERS][MAX_NAME_LENGTH]; //creation de liste d'ordi unique
    int numComputers = findUniqueComputers(connections, numConnections, computers);

    srand(getpid());//choix alea d'une L pour id les tri dont le nom commence par L
    char letters[] = "qdkcyauvwt";
    char nameComputer = letters[rand() % (sizeof(letters) - 1)];

    int choix;
    do {
        printf("\nMENU\n");
        printf("1. Afficher les triplets avec une lettre aléatoire\n");
        printf("2. Deviner le plus sociable parmi 3 ordinateurs\n");
        printf("0. Quitter\n");
        printf("\n");
        printf("Quel est votre choix : ");
        scanf("%d", &choix);

        if (choix == 1) {
            int totalTriplets = 0;
            int tTriplets = 0;

            for (int i = 0; i < numComputers; i++) {
                for (int j = i + 1; j < numComputers; j++) {
                    for (int k = j + 1; k < numComputers; k++) {
                        if (areConnected(connections, numConnections, computers[i], computers[j]) &&
                            areConnected(connections, numConnections, computers[j], computers[k]) &&
                            areConnected(connections, numConnections, computers[i], computers[k])) {

                            totalTriplets++;
                            if (computers[i][0] == nameComputer || computers[j][0] == nameComputer ||
                                computers[k][0] == nameComputer) {
                                tTriplets++;
                                printf("Triplet avec %c: %s, %s, %s\n", nameComputer,
                                       computers[i], computers[j], computers[k]);
                            }
                        }
                    }
                }
            }

            printf("\nNombre total de triplets : %d\n", totalTriplets);
            printf("Nombre de triplets avec au moins un ordinateur commençant par '%c' : %d\n", nameComputer, tTriplets);
        } 
        else if (choix == 2) {
            devine_plus_sociable(connections, numConnections);
        } 
        else if (choix == 0) {
            printf("A bientôt!\n");
        } 
        else {
            printf("\033[0;31mChoix invalide. Veuillez réessayer.\033[0m \n");
        }

    } while (choix != 0);

    return 0;
}
