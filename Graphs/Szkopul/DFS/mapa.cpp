#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> graph;
int verticlesCount, edgesCount;
bool whetherExistsLoop = false;

void searchBranch(int currentVertex, vector<int> &isChecked) {

    if(isChecked[currentVertex] == 1) {

        whetherExistsLoop = true;
        return;
    }

    if(isChecked[currentVertex] == 2) {
        
        return;
    }

    isChecked[currentVertex] = 1;

    for(int vertex : graph[currentVertex]) {


        if(isChecked[vertex] == 2) {
            continue;
        }

        searchBranch(vertex, isChecked);
    }

    isChecked[currentVertex] = 2;

}

void checkWhetherLoopExists(void) {

    if(!whetherExistsLoop) {

        cout << "NIE\n";
        return;
    }

    cout << "TAK\n";

}

void findLoop(void) {

    vector<int> isChecked(verticlesCount + 1, 0);

    for(size_t vertex = 1; vertex <= verticlesCount; ++vertex) {

        if(isChecked[vertex] != 0) {
            continue;
        }

        searchBranch(vertex, isChecked);
    }

    checkWhetherLoopExists();
}

void initializeGraph(void) {

    cin >> verticlesCount >> edgesCount;
    graph.resize(verticlesCount + 1);

    for(size_t edge = 0; edge < edgesCount; ++edge) {

        int vertex1, vertex2;
        cin >> vertex1 >> vertex2;

        graph[vertex1].push_back(vertex2);
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initializeGraph();
    findLoop();

    return EXIT_SUCCESS;
}