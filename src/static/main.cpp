#include "sssp/stats.hpp"
#include "sssp/timer.hpp"
#include "sssp/types.hpp"

#include <stdio.h>
#include <stdlib.h>

void solve(int numNodes, int numEdges, Edge* edgeList, int sourceVertex);

int main() {
    int numNodes = 0;
    int numEdges = 0;
    if (scanf("%d%d", &numNodes, &numEdges) != 2) {
        fprintf(stderr, "Failed to read numNodes and numEdges\n");
        return 1;
    }

    Edge* edgeList = static_cast<Edge*>(malloc(numEdges * sizeof(Edge)));
    if (edgeList == nullptr) {
        fprintf(stderr, "Failed to allocate edge list\n");
        return 1;
    }

    for (int e = 0; e < numEdges; ++e) {
        if (scanf("%d%d%lld", &edgeList[e].u, &edgeList[e].v, &edgeList[e].w) != 3) {
            fprintf(stderr, "Failed to read edge %d\n", e);
            free(edgeList);
            return 1;
        }
    }

    int sourceVertex = 0;
    if (scanf("%d", &sourceVertex) != 1) {
        fprintf(stderr, "Failed to read source vertex\n");
        free(edgeList);
        return 1;
    }

    solve(numNodes, numEdges, edgeList, sourceVertex);
    free(edgeList);
    return 0;
}
