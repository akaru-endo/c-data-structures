#include <stdlib.h>
#include <stdio.h>

typedef struct Edge{
    int to;
    int weight;
    struct Edge *next;

}Edge;

typedef struct {
    int vertex_count;
    Edge **adj;
}Graph;

int graph_init(Graph *graph, int vertex_count){
    graph->adj = calloc((size_t)vertex_count, sizeof *graph->adj);
    if(graph->adj == NULL){
        return 0;
    }
    graph->vertex_count = vertex_count;

    return 1;
}

int graph_add_directed_edge(Graph *graph, int from, int to, int weight){
    Edge *edge = malloc(sizeof *edge);
    
    if(edge == NULL){
        return 0;
    }

    edge ->to = to;
    edge->weight = weight;
    edge->next = graph->adj[from];
    graph->adj[from] = edge;
}

int graph_add_undirected_edge(Graph *graph, int u, int v, int weight){
    if(!graph_add_directed_edge(graph, u, v, weight)){
        return 0;
    }

    if(!graph_add_directed_edge(graph, v, u, weight)){
        return 0;
    }

    return 1;
}