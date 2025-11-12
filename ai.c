#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 15

typedef struct {
    char name[20];
} City;

typedef struct {
    City cities[MAX_CITIES];
    int vertices;
    int** adjacencyMatrix;
} RomaniaMap;

typedef struct {
    int items[MAX_CITIES];
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = -1;
    queue->rear = -1;
    return queue;
}


int isEmpty(Queue* queue) {
    return queue->front == -1;
}


void enqueue(Queue* queue, int item) {
    if (isEmpty(queue)) {
        queue->front = 0;
    }
    queue->items[++queue->rear] = item;
}


int dequeue(Queue* queue) {
    int item = queue->items[queue->front];
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front++;
    }
    return item;
}


Queue* createQueue();
int isEmpty(Queue* queue);
void enqueue(Queue* queue, int item);
int dequeue(Queue* queue);
RomaniaMap* createRomaniaMap();
void addConnection(RomaniaMap* map, int src, int dest, int cost);
void printMap(RomaniaMap* map);
void BFS(RomaniaMap* map, int startNode, int targetNode);
int IDS(RomaniaMap* map, int startNode, int targetNode, int maxDepth);
int bidirectionalSearch(RomaniaMap* map, int startNode, int targetNode);


RomaniaMap* createRomaniaMap() {
    RomaniaMap* map = (RomaniaMap*)malloc(sizeof(RomaniaMap));
    map->vertices = 0;

    map->adjacencyMatrix = (int**)malloc(MAX_CITIES * sizeof(int*));
    for (int i = 0; i < MAX_CITIES; i++) {
        map->adjacencyMatrix[i] = (int*)calloc(MAX_CITIES, sizeof(int));
    }

    return map;
}


void addConnection(RomaniaMap* map, int src, int dest, int cost) {
    map->adjacencyMatrix[src][dest] = cost;
    map->adjacencyMatrix[dest][src] = cost;
}


void printMap(RomaniaMap* map) {
    printf("Romania Map:\n");
    for (int i = 0; i < map->vertices; i++) {
        printf("%s: ", map->cities[i].name);
        for (int j = 0; j < map->vertices; j++) {
            if (map->adjacencyMatrix[i][j] > 0) {
                printf("%s(%dkm) ", map->cities[j].name, map->adjacencyMatrix[i][j]);
            }
        }
        printf("\n");
    }
}


void BFS(RomaniaMap* map, int startNode, int targetNode) {
    // Create a queue for BFS
    Queue* queue = createQueue();

    int visited[MAX_CITIES] = {0};

    
    visited[startNode] = 1;
    enqueue(queue, startNode);

   
    int parent[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) {
        parent[i] = -1; // Initialize parent array
    }

    printf("BFS Traversal from %s to %s: ", map->cities[startNode].name, map->cities[targetNode].name);

    while (!isEmpty(queue)) {
        
        int currentNode = dequeue(queue);
        printf("%s ", map->cities[currentNode].name);

        if (currentNode == targetNode) {
            printf("\nTarget node %s found using BFS.\n", map->cities[targetNode].name);

           
            printf("Path: ");
            int pathNode = targetNode;
            while (pathNode != -1) {
                printf("%s ", map->cities[pathNode].name);
                pathNode = parent[pathNode];
            }

            free(queue); // Free the dynamically allocated queue
            return;
        }

        
        for (int i = 0; i < map->vertices; i++) {
            if (map->adjacencyMatrix[currentNode][i] > 0 && !visited[i]) {
                visited[i] = 1;
                enqueue(queue, i);
                parent[i] = currentNode; // Set the parent of the current node
            }
        }
    }

    printf("\nTarget node %s not found using BFS.\n", map->cities[targetNode].name);
    free(queue); // Free the dynamically allocated queue
}



int IDSUtil(RomaniaMap* map, int startNode, int targetNode, int depth) {
    if (startNode == targetNode) {
        return 1; // Target node found
    }

    if (depth <= 0) {
        return 0; // Reached maximum depth, target node not found
    }

    for (int i = 0; i < map->vertices; i++) {
        if (map->adjacencyMatrix[startNode][i] > 0) {
            if (IDSUtil(map, i, targetNode, depth - 1)) {
                return 1; // Target node found in the subtree
            }
        }
    }

    return 0;
}


int IDS(RomaniaMap* map, int startNode, int targetNode, int maxDepth) {
    for (int depth = 0; depth <= maxDepth; depth++) {
        if (IDSUtil(map, startNode, targetNode, depth)) {
            printf("\nTarget node %s found using IDS.\n", map->cities[targetNode].name);
            return 1;
        }
    }

    printf("\nTarget node %s not found using IDS.\n", map->cities[targetNode].name);
    return 0;
}





int bidirectionalSearch(RomaniaMap* map, int startNode, int targetNode) {
    // Create queues for forward and backward searches
    Queue forwardQueue, backwardQueue;
    forwardQueue.front = -1;
    forwardQueue.rear = -1;
    backwardQueue.front = -1;
    backwardQueue.rear = -1;

   
    int forwardVisited[MAX_CITIES] = {0};
    int backwardVisited[MAX_CITIES] = {0};

    
    int forwardParent[MAX_CITIES];
    int backwardParent[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) {
        forwardParent[i] = -1; 
        backwardParent[i] = -1; 
    }

    forwardVisited[startNode] = 1;
    backwardVisited[targetNode] = 1;
    enqueue(&forwardQueue, startNode);
    enqueue(&backwardQueue, targetNode);

    printf("Bidirectional Search from %s to %s: ", map->cities[startNode].name, map->cities[targetNode].name);

    while (!isEmpty(&forwardQueue) && !isEmpty(&backwardQueue)) {
    
        int forwardCurrentNode = dequeue(&forwardQueue);
        printf("%s ", map->cities[forwardCurrentNode].name);

    
        if (backwardVisited[forwardCurrentNode]) {
            printf("\nIntersection found at %s.\n", map->cities[forwardCurrentNode].name);
            return 1;
        }

        for (int i = 0; i < map->vertices; i++) {
            if (map->adjacencyMatrix[forwardCurrentNode][i] > 0 && !forwardVisited[i]) {
                forwardVisited[i] = 1;
                enqueue(&forwardQueue, i);
                forwardParent[i] = forwardCurrentNode; 
            }
        }

        
        int backwardCurrentNode = dequeue(&backwardQueue);
        printf("%s ", map->cities[backwardCurrentNode].name);

       
        if (forwardVisited[backwardCurrentNode]) {
            printf("\nIntersection found at %s.\n", map->cities[backwardCurrentNode].name);
            return 1;
        }

        for (int i = 0; i < map->vertices; i++) {
            if (map->adjacencyMatrix[backwardCurrentNode][i] > 0 && !backwardVisited[i]) {
                backwardVisited[i] = 1;
                enqueue(&backwardQueue, i);
                backwardParent[i] = backwardCurrentNode; 
            }
        }
    }

    printf("\nNo intersection found.\n");
    return 0;
}

int main() {
    RomaniaMap* romaniaMap = createRomaniaMap();

   
    strcpy(romaniaMap->cities[0].name, "Arad");
    strcpy(romaniaMap->cities[1].name, "Timisoara");
    strcpy(romaniaMap->cities[2].name, "Zerind");
    strcpy(romaniaMap->cities[3].name, "Oradea");
    strcpy(romaniaMap->cities[4].name, "Lugoj");

    romaniaMap->vertices = 5; // Set the number of vertices accordingly

    // Add connections with costs
    addConnection(romaniaMap, 0, 1, 118); // Arad - Timisoara
    addConnection(romaniaMap, 0, 2, 75);  // Arad - Zerind
    addConnection(romaniaMap, 2, 3, 71);  // Zerind - Oradea
    addConnection(romaniaMap, 1, 4, 111); // Timisoara - Lugoj
    // Add other connections...

    // Print the RomaniaMap
    printMap(romaniaMap);

    // Perform BFS starting from Arad (node 0) to Timisoara (node 1)
     BFS(romaniaMap, 0, 1);

    // Perform IDS starting from Arad (node 0) to Timisoara (node 1) with max depth 3
    IDS(romaniaMap, 0, 1, 3);

    // Perform Bidirectional Search starting from Arad (node 0) and Timisoara (node 1)
     bidirectionalSearch(romaniaMap, 0, 1);

    // Free allocated memory
    for (int i = 0; i < MAX_CITIES; i++) {
        free(romaniaMap->adjacencyMatrix[i]);
    }
    free(romaniaMap->adjacencyMatrix);
    free(romaniaMap);

    return 0;
}
