#ifndef TEST_H
#define TEST_H
#include <stdbool.h>

#define MAX_COMPUTERS 100
#define MAX_NAME_LENGTH 10

typedef struct {
    char comp1[MAX_NAME_LENGTH];
    char comp2[MAX_NAME_LENGTH];
} Connection;

//fct de base
bool areConnected(Connection* connections, int numConnections, const char* comp1, const char* comp2);
int findUniqueComputers(Connection* connections, int numConnections, char computers[][MAX_NAME_LENGTH]);

 //fct  a tester
void test_areConnected();
void test_findUniqueComputers();
void test_tripletDetectionLetter();

#endif
