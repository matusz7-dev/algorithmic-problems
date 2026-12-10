#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<vector<int>> graph;
int verticlesCount, edgesCount;

void colourBranch(int currentVertex, int currentColour, vector<int> &verticlesColours) {

    if(verticlesColours[currentVertex] != 0) {

        return;
    }

    verticlesColours[currentVertex] = currentColour;

    for(int vertex : graph[currentVertex]) {

        if(verticlesColours[vertex] != 0) {
            continue;
        }

        colourBranch(vertex, currentColour, verticlesColours);
    }

}

void colourGraph(vector<int> &verticlesColours) {

    int currentColour = 1;
    for(size_t vertex = 1; vertex <= verticlesCount; ++vertex) {

        if(verticlesColours[vertex] != 0) {

            continue;
        }

        colourBranch(vertex, currentColour, verticlesColours);

        ++currentColour;
    }
}

void searchNeighbours(int vertex1, int vertex2) {

    vector<int> neighbours1 = graph[vertex1];

    for(int currentVertex2 : graph[vertex2]) {

        if(find(neighbours1.begin(), neighbours1.end(), currentVertex2) != neighbours1.end()) {

            cout << "TAK\n";
            return;
        }
    }

    cout << "NIE\n";
}

void checkAlliance(int vertex1, int vertex2, vector<int> &verticlesColours) {

    if(verticlesColours[vertex1] != verticlesColours[vertex2]) {

        cout << "NIE\n";
        return;
    }

    searchNeighbours(vertex1, vertex2);

}



void initializeTest(void) {

    vector<int> verticlesColurs(verticlesCount + 1, 0);
    colourGraph(verticlesColurs);

    int queriesCount;
    cin >> queriesCount;

    for(size_t queryIdx = 0; queryIdx < queriesCount; ++queryIdx) {

        
        int vertex1, vertex2;
        cin >> vertex1 >> vertex2;

        checkAlliance(vertex1, vertex2, verticlesColurs);
    }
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
    initializeTest();

    return EXIT_SUCCESS;
}