#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

size_t verticesCount, edgesCount;
vector<vector<int>> transposedGraph;
vector<int> pathsLength;

int findLength(size_t vertex) {

    if(pathsLength[vertex] != -1) {

        return pathsLength[vertex];
    }

    int longestRoute = 0;

    for(const auto &neighbour : transposedGraph[vertex]) {

        longestRoute = max(longestRoute, findLength(neighbour));
    }
    if(longestRoute == 0) {

        pathsLength[vertex] = 0;
        return 0;
    }

    pathsLength[vertex] = longestRoute + 1;
    return longestRoute + 1;
}

void showRoute(size_t vertex, int expectedValue) {

    if(vertex == 1) {

        cout << "1 ";
        return;
    }

    for(const auto &neighbour : transposedGraph[vertex]) {

        if(pathsLength[neighbour] == expectedValue - 1) {

            showRoute(neighbour, expectedValue - 1);
            cout << vertex << " ";
            return;
        }   
    }
}

void findLongestRoute(void) {

    int maxLength = findLength(verticesCount);
    if(maxLength == 0 || maxLength > verticesCount) {

        cout << "IMPOSSIBLE";
        return;
    }
    cout << maxLength << "\n";

    showRoute(verticesCount, maxLength);
}

void initializeGraph(void) {

    cin >> verticesCount >> edgesCount;
    transposedGraph.resize(verticesCount + 1);
    pathsLength.assign(verticesCount + 1, -1);
    pathsLength[1] = 1;

    for(size_t edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

        int a, b;
        cin >> a >> b;
        transposedGraph[b].push_back(a);
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initializeGraph();
    findLongestRoute();
}