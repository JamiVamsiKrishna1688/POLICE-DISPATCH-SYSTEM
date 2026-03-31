#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_LOC 20
#define MAX_NAME 20
#define MAX_CRIMES 50

typedef struct {
    char name[MAX_NAME];
} Location;

typedef struct {
    char location[MAX_NAME];
    char type[MAX_NAME];
    int priority;
    char timestamp[10];
} Crime;

int numLocations;
Location locations[MAX_LOC];
int adj[MAX_LOC][MAX_LOC];
int dist[MAX_LOC];
int prevNode[MAX_LOC];
int visited[MAX_LOC];

int findIndex(char name[]) {
    for (int i = 0; i < numLocations; i++) {
        if (strcmp(locations[i].name, name) == 0)
            return i;
    }
    return -1;
}

void dijkstra(int start) {
    for (int i = 0; i < numLocations; i++) {
        dist[i] = INT_MAX;
        prevNode[i] = -1;
        visited[i] = 0;
    }

    dist[start] = 0;

    for (int count = 0; count < numLocations - 1; count++) {
        int u = -1;
        int minDist = INT_MAX;

        for (int i = 0; i < numLocations; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1) break;

        visited[u] = 1;

        for (int v = 0; v < numLocations; v++) {
            if (!visited[v] && adj[u][v] && dist[u] != INT_MAX &&
                dist[u] + adj[u][v] < dist[v]) {
                dist[v] = dist[u] + adj[u][v];
                prevNode[v] = u;
            }
        }
    }
}

void printPath(int end) {
    if (prevNode[end] != -1) {
        printPath(prevNode[end]);
        printf(" -> ");
    }
    printf("%s", locations[end].name);
}

int main() {

    for (int i = 0; i < MAX_LOC; i++)
        for (int j = 0; j < MAX_LOC; j++)
            adj[i][j] = 0;

    printf("--- Crime Mapping & Patrol Route Planning ---\n");

    printf("Enter number of locations: ");
    scanf("%d", &numLocations);

    for (int i = 0; i < numLocations; i++) {
        printf("Enter location %d: ", i + 1);
        scanf("%s", locations[i].name);
    }

    int numRoads;
    printf("Enter number of roads: ");
    scanf("%d", &numRoads);

    printf("Enter roads (Start End Distance):\n");

    for (int i = 0; i < numRoads; i++) {
        char start[MAX_NAME], end[MAX_NAME];
        int distance;

        scanf("%s %s %d", start, end, &distance);

        int u = findIndex(start);
        int v = findIndex(end);

        if (u == -1 || v == -1) {
            printf("Invalid location! Enter again.\n");
            i--;
            continue;
        }

        adj[u][v] = distance;
        adj[v][u] = distance;
    }

    int numStations;
    char stations[MAX_LOC][MAX_NAME];

    printf("Enter number of police stations: ");
    scanf("%d", &numStations);

    printf("Enter station locations:\n");

    for (int i = 0; i < numStations; i++)
        scanf("%s", stations[i]);

    char crimeTypes[4][MAX_NAME] = {"Murder", "Robbery", "Theft", "Vandalism"};
    int crimePriorities[4] = {1,2,3,4};

    printf("\nCrime priorities loaded: Murder(1) Robbery(2) Theft(3) Vandalism(4)\n");

    int numCrimes;
    Crime crimes[MAX_CRIMES];

    printf("\nEnter number of crime reports: ");
    scanf("%d", &numCrimes);
    getchar();

    for (int i = 0; i < numCrimes; i++) {

        char input[50];

        printf("Crime %d (Location, Type): ", i + 1);
        fgets(input, sizeof(input), stdin);

        sscanf(input, "%[^,], %s", crimes[i].location, crimes[i].type);

        crimes[i].priority = 100;

        for (int j = 0; j < 4; j++) {
            if (strcmp(crimes[i].type, crimeTypes[j]) == 0)
                crimes[i].priority = crimePriorities[j];
        }

        strcpy(crimes[i].timestamp, "12:00");
    }

    for (int i = 0; i < numCrimes - 1; i++) {
        for (int j = i + 1; j < numCrimes; j++) {
            if (crimes[i].priority > crimes[j].priority) {
                Crime temp = crimes[i];
                crimes[i] = crimes[j];
                crimes[j] = temp;
            }
        }
    }

    printf("\n--- Processing Crimes by Priority ---\n");

    for (int i = 0; i < numCrimes; i++) {

        int crimeIndex = findIndex(crimes[i].location);

        if (crimeIndex == -1) {
            printf("Invalid crime location!\n");
            continue;
        }

        int nearestStation = -1;
        int minDistance = INT_MAX;

        for (int j = 0; j < numStations; j++) {

            int stationIndex = findIndex(stations[j]);

            if (stationIndex == -1)
                continue;

            dijkstra(stationIndex);

            if (dist[crimeIndex] < minDistance) {
                minDistance = dist[crimeIndex];
                nearestStation = stationIndex;
            }
        }

        printf("\nCrime: %s at %s\n", crimes[i].type, crimes[i].location);
        printf("Nearest Police Station: %s\n", locations[nearestStation].name);

        dijkstra(nearestStation);

        printf("Patrol Route: ");
        printPath(crimeIndex);

        printf("\nDistance: %d\n", minDistance);
        printf("-----------------------------------\n");
    }

    printf("\n--- Final Crime Log ---\n");

    for (int i = 0; i < numCrimes; i++) {
        printf("Location %s -> %s , %s\n",
               crimes[i].location,
               crimes[i].type,
               crimes[i].timestamp);
    }

    return 0;
}