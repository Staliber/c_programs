#include <stdio.h>
#include <stdlib.h>
#define MAX 100
int graph[MAX][MAX];  // adjacency matrix
int stack_arr[MAX];
int top = -1;
int n, edges;
// color: 0 = unvisited, 1 = visiting (in recursion stack), 2 = visited
int color[MAX];
void push_stack(int v) {
    if (top >= MAX - 1) {
        fprintf(stderr, "Error: stack overflow\n");
        exit(EXIT_FAILURE);
    }
    stack_arr[++top] = v;
}
// dfs returns 1 if a cycle is detected, 0 otherwise
int dfs(int v) {
    color[v] = 1; // visiting

    for (int i = 0; i < n; i++) {
        if (graph[v][i]) {
            if (color[i] == 1) {
                // back edge -> cycle
                return 1;
            } else if (color[i] == 0) {
                if (dfs(i))
                    return 1; // propagate cycle detection
            }
        }
    }

    color[v] = 2; // visited
    push_stack(v);
    return 0;
}
void topologicalSort() {
    // initialize colors
    for (int i = 0; i < n; i++) color[i] = 0;
    top = -1;

    for (int i = 0; i < n; i++) {
        if (color[i] == 0) {
            if (dfs(i)) {
                printf("Graph contains a cycle. Topological sort not possible.\n");
                return;
            }
        }
    }
    printf("Topological Sort Order:\n");
    while (top != -1)
        printf("%d ", stack_arr[top--]);
    printf("\n");
}
int main() {
    printf("Enter number of vertices: ");
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0 || n > MAX) {
        fprintf(stderr, "Invalid number of vertices. Must be 1..%d\n", MAX);
        return 1;
    }
    printf("Enter number of edges: ");
    if (scanf("%d", &edges) != 1) return 0;
    if (edges < 0 || edges > n * n) {
        fprintf(stderr, "Invalid number of edges.\n");
        return 1;
    }
    // initialize adjacency matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            graph[i][j] = 0;
    printf("Enter edges (u v) meaning u -> v, vertices numbered 0..%d:\n", n - 1);
    for (int i = 0; i < edges; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) {
            fprintf(stderr, "Invalid input format for edge %d.\n", i + 1);
            return 1;
        }
        if (u < 0 || u >= n || v < 0 || v >= n) {
            fprintf(stderr, "Edge (%d %d) has vertex out of range 0..%d\n", u, v, n - 1);
            return 1;
        }
        graph[u][v] = 1;
    }
    topologicalSort(); 
    return 0;
} 
