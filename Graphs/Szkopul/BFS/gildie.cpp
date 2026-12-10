#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> graph;
int verticlesCount, edgesCount;

bool checkIsPossible() {

    for(size_t vertex = 1; vertex <= verticlesCount; ++vertex) {

        if(graph[vertex].size() == 0) {

            return false;
        }
    }

    return true;
}

void displayVerticlesColours(vector<int> &verticlesColours) {

    for(size_t vertex = 1; vertex <= verticlesCount; ++vertex) {

        if(verticlesColours[vertex] == 1) {
            cout << "K\n";
            continue;
        }

        cout << "S\n";
    }
}

void colourVertex(int currentVertex, vector<int> &verticlesColours) {

    bool isTwoColour = false;

    for(int vertex : graph[currentVertex]) {

        if(verticlesColours[vertex] == 0) {
            continue;
        }

        if(verticlesColours[vertex] == 2) {

            isTwoColour = true;
            break;
        }
    }

    if(!isTwoColour) {
        verticlesColours[currentVertex] = 2;
        return;
    }
    
    verticlesColours[currentVertex] = 1;

}

void addVerticlesToQueue(int currentVertex, vector<int> &toBeVisited, vector<int> &verticlesColours) {

    for(int vertex : graph[currentVertex]) {

        if(verticlesColours[vertex] != 0) {

            continue;
        }

        colourVertex(vertex, verticlesColours);

        toBeVisited.push_back(vertex);

    }

}

void colourBranch(int primeVertex, vector<int> &verticlesColours) {

    vector<int> toBeVisited;
    toBeVisited.push_back(primeVertex);

    verticlesColours[primeVertex] = 1;

    size_t vertexIdx = 0;

    while(vertexIdx < toBeVisited.size()) {

        int currentVertex = toBeVisited[vertexIdx];
        ++vertexIdx;

        addVerticlesToQueue(currentVertex, toBeVisited, verticlesColours);
    }

}


void colourGraph(void) {

    if(checkIsPossible() == false) {
        cout << "NIE\n";
        return;
    }

    vector<int> verticlesColours(verticlesCount + 1, 0);

    for(size_t vertex = 1; vertex <= verticlesCount; ++vertex) {

        if(verticlesColours[vertex] != 0) {
            continue;
        }

        colourBranch(vertex, verticlesColours);
    }

    cout << "TAK\n";

    displayVerticlesColours(verticlesColours);

}

void initializeGraph(void) {

    cin >> verticlesCount >> edgesCount;

    graph.resize(verticlesCount + 1);

    for(size_t edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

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
    colourGraph();

    return EXIT_SUCCESS;
}