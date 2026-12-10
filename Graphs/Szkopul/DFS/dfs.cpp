#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<vector<int>> graph;
vector<int> onesNeighbours;
size_t verticlesCount, edgesCount;

void initializeGraph() {

    cin >> verticlesCount >> edgesCount;

    graph.resize(verticlesCount + 1);

    for(size_t edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

        int edge1, edge2;
        cin >> edge1 >> edge2;

        graph[edge1].push_back(edge2);
        graph[edge2].push_back(edge1);
    }
}

void searchBranch(int currentVerticle, vector<int> &isVisited) {

    if(isVisited[currentVerticle] == 1) {
        return;
    }

    isVisited[currentVerticle] = 1;

    onesNeighbours.push_back(currentVerticle);

    for(size_t vertexIdx = 0; vertexIdx < graph[currentVerticle].size(); ++vertexIdx) {

        searchBranch(graph[currentVerticle][vertexIdx], isVisited);
    }

}

void findOneNeighbours() {

    vector<int> isVisited(verticlesCount + 1, 0);

    searchBranch(1, isVisited);
}

void showNeighbours() {

    cout << onesNeighbours.size() << "\n";

    sort(onesNeighbours.begin(), onesNeighbours.end());

    for(size_t vertexIdx = 0; vertexIdx < onesNeighbours.size(); ++vertexIdx) {

        cout << onesNeighbours[vertexIdx] << " ";
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //

    initializeGraph();
    findOneNeighbours();
    showNeighbours();

}