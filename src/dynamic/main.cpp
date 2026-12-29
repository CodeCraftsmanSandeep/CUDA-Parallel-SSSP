#include "sssp/types.hpp"

#include <stdio.h>
#include <stdlib.h>

void solve(int numNodes, int sourceVertex, int numQueries, Queries* inputQueries);

int main() {
    int numNodes = 0;
    if (scanf("%d", &numNodes) != 1) {
        fprintf(stderr, "Failed to read numNodes\n");
        return 1;
    }

    int sourceVertex = 0;
    if (scanf("%d", &sourceVertex) != 1) {
        fprintf(stderr, "Failed to read source vertex\n");
        return 1;
    }

    int numQueries = 0;
    if (scanf("%d", &numQueries) != 1) {
        fprintf(stderr, "Failed to read numQueries\n");
        return 1;
    }

    Queries* inputQueries = new Queries[numQueries];
    for (int i = 0; i < numQueries; ++i) {
        char ch = 0;
        do {
            ch = static_cast<char>(getchar());
        } while (ch == ' ' || ch == '\n');

        inputQueries[i].command = ch;
        if (scanf("%d", &inputQueries[i].n) != 1) {
            fprintf(stderr, "Failed to read query size\n");
            delete[] inputQueries;
            return 1;
        }

        if (inputQueries[i].command == '+') {
            inputQueries[i].data.edgesToAdd =
                static_cast<Edge*>(malloc(inputQueries[i].n * sizeof(Edge)));
            for (int j = 0; j < inputQueries[i].n; ++j) {
                scanf("%d %d %lld",
                      &inputQueries[i].data.edgesToAdd[j].u,
                      &inputQueries[i].data.edgesToAdd[j].v,
                      &inputQueries[i].data.edgesToAdd[j].w);
            }
        } else if (inputQueries[i].command == '?') {
            if (inputQueries[i].n == -1) {
                inputQueries[i].data.verticesToKnow = nullptr;
            } else {
                inputQueries[i].data.verticesToKnow =
                    static_cast<int*>(malloc(inputQueries[i].n * sizeof(int)));
                for (int j = 0; j < inputQueries[i].n; ++j) {
                    scanf("%d", &inputQueries[i].data.verticesToKnow[j]);
                }
            }
        } else {
            printf("Invalid command: %c\n", inputQueries[i].command);
            delete[] inputQueries;
            return 1;
        }
    }

    solve(numNodes, sourceVertex, numQueries, inputQueries);
    delete[] inputQueries;
    return 0;
}
