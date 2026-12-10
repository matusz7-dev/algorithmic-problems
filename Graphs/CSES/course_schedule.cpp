#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<vector<int>> graph;
size_t verticesNumbers, edgesCount;
vector<int> toposortOrder;
vector<int> isVisited;

bool isCycle = false;

void searchVertex(size_t vertex) {

    if(isVisited[vertex] != -1 || isCycle) {
        return;
    }

    isVisited[vertex] = 0;

    for(const auto &neighbours : graph[vertex]) {

        if(isVisited[neighbours] == 0) {
            isCycle = true;
            return;
        }

        if(isVisited[neighbours] == 1) {
            continue;
        }

        searchVertex(neighbours);
    }
    isVisited[vertex] = 1;
    toposortOrder.push_back(vertex);

}

void showToposort(void) {

    for(size_t vertexIdx = 1; vertexIdx <= verticesNumbers; ++vertexIdx) {

        if(isVisited[vertexIdx] == 1) {
            continue;
        }

        searchVertex(vertexIdx);
    }

    if(isCycle) {
        cout << "IMPOSSIBLE\n";
        return;
    }

    for(size_t vertexIdx = toposortOrder.size(); vertexIdx-- > 0;) {

        cout << toposortOrder[vertexIdx] << '\n';
    }
}

void intializeGraph(void) {

    cin >> verticesNumbers >> edgesCount;

    graph.resize(verticesNumbers + 1);
    isVisited.assign(verticesNumbers + 1, -1);

    for(size_t edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

        int vertexA, vertexB;
        cin >> vertexA >> vertexB;
        graph[vertexA].push_back(vertexB);
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    intializeGraph();
    showToposort();
}