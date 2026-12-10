#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> graph;
vector<int> visitedVerticles;
int verticlesCount, edgesCount;

void showVisitedVerticles(void) {

    for(size_t vertexIdx = 0; vertexIdx < verticlesCount; ++vertexIdx) {

        cout << visitedVerticles[vertexIdx] << "\n";
    }
}

void addVerticlesToQueue(vector<int> &verticles, vector<int> &toBeVisited, vector<int> &isVisited) {

    for(int vertex : verticles) {

        if(isVisited[vertex] != 0) {
            continue;
        }

        isVisited[vertex] = 1;

        toBeVisited.push_back(vertex);
    }
}

void searchBranch(int currentVertex, vector<int> &isVisited) {

    vector<int> toBeVisited;

    toBeVisited.push_back(currentVertex);
    isVisited[currentVertex] = 1;

    size_t vertexIdx = 0;

    while(vertexIdx < toBeVisited.size()) {

        int newVertex = toBeVisited[vertexIdx];
        ++vertexIdx;

        visitedVerticles.push_back(newVertex);

        addVerticlesToQueue(graph[newVertex], toBeVisited, isVisited);

    }


}

void searchGraph(void) {

    vector<int> isVisited(verticlesCount + 1, 0);

    for(size_t vertex = 1; vertex <= verticlesCount; ++vertex) {

        if(isVisited[vertex] != 0) {
            continue;
        }

        searchBranch(vertex, isVisited);
    }

    showVisitedVerticles();
}

void initializeGraph(void) {

    cin >> verticlesCount >> edgesCount;
    graph.resize(verticlesCount + 1);

    for(size_t edge = 0; edge < edgesCount; ++edge) {

        int vertex1, vertex2;
        cin >> vertex1 >> vertex2;
        graph[vertex1].push_back(vertex2);
        graph[vertex2].push_back(vertex1);
    }
}



int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initializeGraph();
    searchGraph();


    return EXIT_SUCCESS;
}