#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

#define N 17
#define INF 99999

// Node names
char *names[N] = {
"GATE","AUDITORIUM","OAT","POLY","GROUND",
"MAIN_BLOCK","LIBRARY_BLOCK","PARKING",
"RED_BUILDING","IT_BLOCK","CANTEEN",
"WORKSHOP","ENV_LAB","BLUE_SHED",
"CRICKET_GROUND","VOLLEY_COURT","HOSTEL"
};

// Fixed crowd factors for entering each location.
float crowd[N] = {
1.0,1.8,1.0,1.2,1.5,2.0,1.3,1.6,1.0,1.1,1.7,
1.2,1.1,1.0,1.4,1.2,1.3
};

// Base graph
int base[N][N];

// Build graph from edges
void initGraph() {
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            base[i][j] = (i==j)?0:INF;

    int edges[][3] = {
        {0,1,7},{1,2,5},{2,3,8},{3,4,10},
        {1,5,6},{5,6,4},{6,4,3},
        {0,7,6},{7,8,3},{8,9,4},{9,10,2},
        {5,11,3},{11,12,2},
        {6,13,3},{13,14,4},{14,15,2},{15,16,3},
        {5,7,8},{7,12,4},{8,12,3},
        {6,10,4},{5,13,5},{3,13,6},
        {4,14,5},{10,15,3},{9,15,4}
    };

    int m = sizeof(edges)/sizeof(edges[0]);

    for(int i=0;i<m;i++){
        int a=edges[i][0], b=edges[i][1], w=edges[i][2];
        base[a][b]=w;
        base[b][a]=w;
    }
}

// Print path
void printPath(int parent[], int v){
    if(parent[v]==-1){
        printf("%s",names[v]);
        return;
    }
    printPath(parent,parent[v]);
    printf(" -> %s",names[v]);
}

// Apply the selected routing scenario to the base graph.
void buildGraph(int g[N][N], int useBlock, int b1, int b2, int useCrowd){
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            if(base[i][j]==INF) g[i][j]=INF;
            else{
                // block edge
                if(useBlock && ((i==b1 && j==b2)||(i==b2 && j==b1))){
                    g[i][j]=INF;
                } else {
                    if(useCrowd)
                        g[i][j]=(int)(base[i][j]*crowd[j]);
                    else
                        g[i][j]=base[i][j];
                }
            }
        }
    }
}

// Dijkstra
void dijkstra(int g[N][N], int src, int dst){
    int d[N], visited[N]={0}, parent[N];

    for(int i=0;i<N;i++){
        d[i]=INF;
        parent[i]=-1;
    }

    d[src]=0;

    for(int i=0;i<N;i++){
        int u=-1;
        for(int j=0;j<N;j++)
            if(!visited[j] && (u==-1 || d[j]<d[u]))
                u=j;

        if(u==-1 || d[u]==INF) break;

        visited[u]=1;

        for(int v=0;v<N;v++){
            if(g[u][v]!=INF && g[u][v]!=0){
                if(d[u]+g[u][v]<d[v]){
                    d[v]=d[u]+g[u][v];
                    parent[v]=u;
                }
            }
        }
    }

    if(d[dst]==INF){
        printf("No path found\n");
        return;
    }

    printf("Route cost: %d\nPath: ",d[dst]);
    printPath(parent,dst);
    printf("\n");
}

// Show nodes
void showNodes(){
    printf("\nLocations:\n");
    for(int i=0;i<N;i++)
        printf("%d. %s\n",i,names[i]);
}

// Return zero on end of input. Retry malformed or out-of-range entries.
int readIndex(const char *prompt, int minimum, int maximum, int *result) {
    char line[64];
    for (;;) {
        fputs(prompt, stdout);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) {
            return 0;
        }
        if (!strchr(line, '\n') && !feof(stdin)) {
            int character;
            do {
                character = getchar();
            } while (character != '\n' && character != EOF);
            puts("Input is too long.");
            continue;
        }

        char *end;
        errno = 0;
        long value = strtol(line, &end, 10);
        if (end != line && errno == 0 && value >= minimum && value <= maximum) {
            while (isspace((unsigned char)*end)) {
                ++end;
            }
            if (*end == '\0') {
                *result = (int)value;
                return 1;
            }
        }
        printf("Enter an integer from %d to %d.\n", minimum, maximum);
    }
}

int main(void) {
    initGraph();

    for (;;) {
        int choice;
        puts("\n--- CAMPUS NAVIGATION ---");
        puts("1. Shortest Path");
        puts("2. Crowd-Weighted Path");
        puts("3. Simulate Road Block");
        puts("4. Exit");
        if (!readIndex("Choice: ", 1, 4, &choice) || choice == 4) {
            break;
        }

        int source, destination;
        showNodes();
        if (!readIndex("Enter source index: ", 0, N - 1, &source) ||
            !readIndex("Enter destination index: ", 0, N - 1, &destination)) {
            break;
        }

        int blockedFirst = 0, blockedSecond = 0;
        if (choice == 3) {
            if (!readIndex("Enter first index of blocked road: ", 0, N - 1, &blockedFirst) ||
                !readIndex("Enter second index of blocked road: ", 0, N - 1, &blockedSecond)) {
                break;
            }
            if (blockedFirst == blockedSecond || base[blockedFirst][blockedSecond] == INF) {
                puts("There is no direct road between those locations.");
                continue;
            }
            printf("Blocked road: %s <-> %s\n", names[blockedFirst], names[blockedSecond]);
        }

        int graph[N][N];
        buildGraph(graph, choice == 3, blockedFirst, blockedSecond, choice == 2);
        dijkstra(graph, source, destination);
    }
    return 0;
}
