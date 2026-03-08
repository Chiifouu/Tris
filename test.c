#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>
#include "test.h"


void test_areConnected(){
    Connection testConnections[] = {
        {"ordiA", "ordiB"},
        {"ordiC", "ordiD"}
    };

    assert(areConnected(testConnections, 2, "ordiA", "ordiB") == true);  //test
    assert(areConnected(testConnections, 2, "ordiB", "ordiA") == true);  //inversement si symetrique
    assert(areConnected(testConnections, 2, "ordiA", "ordiC") == false); // pas connecté
    printf("test_areConnected réussi avec succes !\n");
}

void test_findUniqueComputers(){
    Connection testConnections[] = {
        {"ordiA", "ordiB"},
        {"ordiB", "ordiC"},
        {"ordiA", "ordiC"},
        {"ordiD", "ordiE"}
    };

    char computers[MAX_COMPUTERS][MAX_NAME_LENGTH]; // stock nom unique d'ordi extraits
    int count = findUniqueComputers(testConnections, 4, computers);

    assert(count == 5); // dois trouver 5 noms uniques
    printf("test_findUniqueComputers réussi avec succès !\n");
}



void test_tripletDetectionLetter(){
    Connection connections[] = { //co qui forme deux troplet 
        {"aa", "bb"}, {"bb", "cc"}, {"cc", "aa"},  // triplet 1 avec 'a'
        {"dd", "ee"}, {"ee", "ff"}, {"ff", "dd"},  // triplet 2 sans 'a'
        {"gg", "hh"}                               // co incomplete
    };

    int numConnections = sizeof(connections) / sizeof(connections[0]);

    //exctraction des ordi uniques
    char computers[MAX_COMPUTERS][MAX_NAME_LENGTH];
    int numComputers = findUniqueComputers(connections, numConnections, computers);

    int tTriplets = 0;

    for (int i = 0; i < numComputers; i++){ // recherche de tout les triplets connecter
        for (int j = i + 1; j < numComputers; j++) {
            for (int k = j + 1; k < numComputers; k++) { 
                // si 1 triplet completement co
                if (areConnected(connections, numConnections, computers[i], computers[j]) &&
                    areConnected(connections, numConnections, computers[j], computers[k]) &&
                    areConnected(connections, numConnections, computers[i], computers[k])) {

                    //compte seulement ceux commencant par 'a'
                    if (computers[i][0] == 'a' || computers[j][0] == 'a' || computers[k][0] == 'a'){
                        tTriplets++;
                    }
                }
            }
        }
    }

    assert(tTriplets == 1);// 1 seul troplet avec un nom de pc qui commence par a
    printf("test tripletDetectionLetter réussi !\n");
};

int main(){
    test_areConnected();
    test_findUniqueComputers();
    test_tripletDetectionLetter();

    printf("Succès !\n");
    return 0;
}