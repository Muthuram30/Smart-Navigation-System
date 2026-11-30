#include <stdio.h>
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

// Crowd values (same as HTML)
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

// Get node index
int getId(char name[]){
    for(int i=0;i<N;i++)
        if(strcmp(name,names[i])==0) return i;
    return -1;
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

// Build graph (like JS buildGraph)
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

        if(u==-1) break;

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

    printf("Distance: %d\nPath: ",d[dst]);
    printPath(parent,dst);
    printf("\n");
}

// Show nodes
void showNodes(){
    printf("\nLocations:\n");
    for(int i=0;i<N;i++)
        printf("%d. %s\n",i,names[i]);
}

// MAIN
int main(){
    initGraph();

    int choice;

    while(1){
        printf("\n--- CAMPUS NAVIGATION ---\n");
        printf("1. Shortest Path\n");
        printf("2. Less Crowded Path\n");
        printf("3. Simulate Road Block\n");
        printf("4. Exit\nChoice: ");
        scanf("%d",&choice);

        if(choice==4) break;

        showNodes();

        int src,dst;
        printf("Enter source index: ");
        scanf("%d",&src);
        printf("Enter destination index: ");
        scanf("%d",&dst);

        int g[N][N];

        if(choice==1){
            buildGraph(g,0,0,0,0);
            printf("\n[Shortest Path - Dijkstra]\n");
            dijkstra(g,src,dst);
        }

        else if(choice==2){
            buildGraph(g,0,0,0,1);
            printf("\n[Less Crowded Path]\n");
            dijkstra(g,src,dst);
        }

        else if(choice==3){
            int b1,b2;
            printf("Enter node1 to block: ");
            scanf("%d",&b1);
            printf("Enter node2 to block: ");
            scanf("%d",&b2);

            buildGraph(g,1,b1,b2,0);

            printf("\n[Blocked Edge: %s <-> %s]\n",names[b1],names[b2]);
            printf("Rerouting...\n");

            dijkstra(g,src,dst);
        }
    }

    return 0;
}
