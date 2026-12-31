/* Undirected graph using an adjacency matrix; vertices are numbered 0..V-1.
 * Adding an edge is O(1); BFS and DFS are O(V^2) with this matrix.
 * BFS uses a queue to visit by distance; DFS uses recursion to go deep first.
 */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define VERTEX_COUNT 5

typedef struct {
    bool edge[VERTEX_COUNT][VERTEX_COUNT];
} Graph;

static bool add_edge(Graph *graph, size_t from, size_t to) {
    if (graph == NULL || from >= VERTEX_COUNT || to >= VERTEX_COUNT) return false;
    graph->edge[from][to] = true;
    graph->edge[to][from] = true;
    return true;
}

static void bfs(const Graph *graph, size_t start, bool visited[VERTEX_COUNT],
                size_t order[VERTEX_COUNT], size_t *length) {
    size_t queue[VERTEX_COUNT], head = 0, tail = 0;
    visited[start] = true;
    queue[tail++] = start;
    *length = 0;
    while (head < tail) {
        size_t current = queue[head++];
        order[(*length)++] = current;
        for (size_t next = 0; next < VERTEX_COUNT; ++next) {
            if (graph->edge[current][next] && !visited[next]) {
                visited[next] = true;
                queue[tail++] = next;
            }
        }
    }
}

static void dfs_visit(const Graph *graph, size_t current,
                      bool visited[VERTEX_COUNT],
                      size_t order[VERTEX_COUNT], size_t *length) {
    visited[current] = true;
    order[(*length)++] = current;
    for (size_t next = 0; next < VERTEX_COUNT; ++next)
        if (graph->edge[current][next] && !visited[next])
            dfs_visit(graph, next, visited, order, length);
}

static void dfs(const Graph *graph, size_t start, bool visited[VERTEX_COUNT],
                size_t order[VERTEX_COUNT], size_t *length) {
    *length = 0;
    dfs_visit(graph, start, visited, order, length);
}

int main(void) {
    Graph graph = {0};
    bool visited[VERTEX_COUNT] = {false};
    size_t order[VERTEX_COUNT], length = 0;
    assert(add_edge(&graph, 0, 1));
    assert(add_edge(&graph, 0, 2));
    assert(add_edge(&graph, 1, 3));
    assert(add_edge(&graph, 2, 4));
    assert(!add_edge(&graph, 0, VERTEX_COUNT));
    bfs(&graph, 0, visited, order, &length);
    assert(length == 5);
    const size_t expected_bfs[] = {0, 1, 2, 3, 4};
    for (size_t i = 0; i < length; ++i) assert(order[i] == expected_bfs[i]);
    for (size_t i = 0; i < VERTEX_COUNT; ++i) visited[i] = false;
    dfs(&graph, 0, visited, order, &length);
    assert(length == 5 && order[0] == 0);
    printf("BFS: ");
    for (size_t i = 0; i < length; ++i) printf("%zu%s", expected_bfs[i], i + 1 == length ? "\n" : " ");
    printf("DFS: ");
    for (size_t i = 0; i < length; ++i) printf("%zu%s", order[i], i + 1 == length ? "\n" : " ");
    puts("Graph traversal tests passed.");
    return 0;
}
