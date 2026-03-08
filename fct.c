#include <stdbool.h>
#include <string.h>
#include "test.h"

bool areConnected(Connection* connections, int numConnections, const char* comp1, const char* comp2){
    for (int i = 0; i < numConnections; i++) {
        if ((strcmp(connections[i].comp1, comp1) == 0 && strcmp(connections[i].comp2, comp2) == 0) ||
            (strcmp(connections[i].comp1, comp2) == 0 && strcmp(connections[i].comp2, comp1) == 0)) {
            return true;
        }
    }
    return false;
}


int findUniqueComputers(Connection* connections, int numConnections, char computers[][MAX_NAME_LENGTH]){
    int count = 0;
    bool found;

    for (int i = 0; i < numConnections; i++) {
        found = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(computers[j], connections[i].comp1) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            strcpy(computers[count], connections[i].comp1);
            count++;
        }

        found = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(computers[j], connections[i].comp2) == 0) {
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
