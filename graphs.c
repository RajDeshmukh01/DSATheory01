#include <stdio.h>
#include <stdlib.h>
#define MAX 100


int queue[MAX];
int front = -1, rear = -1;

void resetQueue()
{
    front = -1;
    rear = -1;
}

void enqueue(int value)
{
    if (rear == MAX - 1)
        return;
    if (front == -1)
        front = 0;
    queue[++rear] = value;
}

int dequeue()
{
    if (front == -1 || front > rear)
        return -1;
    return queue[front++];
}

/
int stack[MAX];
int top = -1;

void push(int value)
{
    if (top == MAX - 1)
        return;
    stack[++top] = value;
}

int pop()
{
    if (top == -1)
        return -1;
    return stack[top--];
}

-
void BFTAdjMatrix(int graph[MAX][MAX], int n, int start)
{
    int visited[MAX] = {0};
    resetQueue();
    enqueue(start);
    visited[start] = 1;
    printf("BFT (Adjacency Matrix): ");
    while (front != -1 && front <= rear)
    {
        int current = dequeue();
        printf("%d ", current);
        for (int i = 0; i < n; i++)
        {
            if (graph[current][i] == 1 && !visited[i])
            {
                enqueue(i);
                visited[i] = 1;
            }
        }
    }
    printf("\n");
}

void DFTAdjMatrix(int graph[MAX][MAX], int n, int start)
{
    int visited[MAX] = {0};
    top = -1;
    push(start);
    printf("DFT (Adjacency Matrix): ");
    while (top != -1)
    {
        int current = pop();
        if (!visited[current])
        {
            printf("%d ", current);
            visited[current] = 1;
            for (int i = n - 1; i >= 0; i--)
            {
                if (graph[current][i] == 1 && !visited[i])
                    push(i);
            }
        }
    }
    printf("\n");
}

struct Node
{
    int vertex;
    struct Node* next;
};

struct Graph
{
    int numVertices;
    struct Node** adjLists;
    int* visited;
};

struct Node* createNode(int v)
{
    struct Node* newNode = malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

struct Graph* createGraph(int vertices)
{
    struct Graph* graph = malloc(sizeof(struct Graph));
    graph->numVertices = vertices;
    graph->adjLists = malloc(vertices * sizeof(struct Node*));
    graph->visited = malloc(vertices * sizeof(int));
    for (int i = 0; i < vertices; i++)
    {
        graph->adjLists[i] = NULL;
        graph->visited[i] = 0;
    }
    return graph;
}

void addEdge(struct Graph* graph, int src, int dest)
{
    struct Node* newNode = createNode(dest);
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;

    newNode = createNode(src);
    newNode->next = graph->adjLists[dest];
    graph->adjLists[dest] = newNode;
}

void BFTAdjList(struct Graph* graph, int startVertex)
{
    struct Node* adjList;
    resetQueue();
    enqueue(startVertex);
    graph->visited[startVertex] = 1;
    printf("BFT (Adjacency List): ");
    while (front != -1 && front <= rear)
    {
        int currentVertex = dequeue();
        printf("%d ", currentVertex);
        adjList = graph->adjLists[currentVertex];
        while (adjList)
        {
            int adjVertex = adjList->vertex;
            if (!graph->visited[adjVertex])
            {
                graph->visited[adjVertex] = 1;
                enqueue(adjVertex);
            }
            adjList = adjList->next;
        }
    }
    printf("\n");
}

void DFTAdjList(struct Graph* graph, int startVertex)
{
    struct Node* adjList;
    top = -1;
    push(startVertex);
    printf("DFT (Adjacency List): ");
    while (top != -1)
    {
        int currentVertex = pop();
        if (!graph->visited[currentVertex])
        {
            printf("%d ", currentVertex);
            graph->visited[currentVertex] = 1;
            adjList = graph->adjLists[currentVertex];
            while (adjList)
            {
                if (!graph->visited[adjList->vertex])
                    push(adjList->vertex);
                adjList = adjList->next;
            }
        }
    }
    printf("\n");
}

void resetVisited(struct Graph* graph)
{
    for (int i = 0; i < graph->numVertices; i++)
        graph->visited[i] = 0;
}

void freeGraph(struct Graph* graph)
{
    for (int i = 0; i < graph->numVertices; i++)
    {
        struct Node* cur = graph->adjLists[i];
        while (cur)
        {
            struct Node* nxt = cur->next;
            free(cur);
            cur = nxt;
        }
    }
    free(graph->adjLists);
    free(graph->visited);
    free(graph);
}

int main()
{
    int n, edges, src, dest;
    printf("Enter the number of vertices: ");
    scanf("%d", &n);
    if (n <= 0 || n > MAX)
    {
        printf("Vertices must be between 1 and %d\n", MAX);
        return 1;
    }

    static int graph[MAX][MAX] = {0};
    printf("Enter the number of edges: ");
    scanf("%d", &edges);
    printf("Enter the edges (src dest):\n");
    for (int i = 0; i < edges; i++)
    {
        scanf("%d %d", &src, &dest);
        if (src < 0 || src >= n || dest < 0 || dest >= n)
        {
            printf("Invalid edge, skipping.\n");
            continue;
        }
        graph[src][dest] = 1;
        graph[dest][src] = 1; // undirected
    }

    BFTAdjMatrix(graph, n, 0);
    DFTAdjMatrix(graph, n, 0);

    // Build the list graph from the matrix so every edge is added exactly once
    struct Graph* adjListGraph = createGraph(n);
    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            if (graph[i][j] == 1)
                addEdge(adjListGraph, i, j);
        }
    }

    BFTAdjList(adjListGraph, 0);
    resetVisited(adjListGraph);
    DFTAdjList(adjListGraph, 0);

    freeGraph(adjListGraph);
    return 0;
}