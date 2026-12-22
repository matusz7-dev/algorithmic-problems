#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

size_t verticesCount, edgesCount;
vector<int> verticesSCC;

void dfsGraph(
    int vertex,
    vector<vector<int>> &graph,
    vector<bool> &isVisited,
    stack<int> &verticesOrder
) {

    if(isVisited[vertex]) { return; }
    isVisited[vertex] = 1;

    for(const auto &neighbour : graph[vertex]) {

        if(!isVisited[neighbour]) {

            dfsGraph(neighbour, graph, isVisited, verticesOrder);
        }
    }
    verticesOrder.push(vertex);
}

void dfsTransposedGraph(

    int vertex,
    vector<vector<int>> &transposedGraph,
    vector<bool> &isVisited,
    int sccId
) {

    if(isVisited[vertex]) { return; }
    isVisited[vertex] = 1;

    for(const auto &neighbour : transposedGraph[vertex]) {

        if(!isVisited[neighbour]) {

            dfsTransposedGraph(neighbour, transposedGraph, isVisited, sccId);
        }
    }
    verticesSCC[vertex] = sccId;
}

void colourSCC(void) {

    cin >> verticesCount >> edgesCount;
    vector<vector<int>> graph(verticesCount + 1);
    vector<bool> isVisitedGraph(verticesCount + 1, 0);
    vector<vector<int>> transposedGraph(verticesCount + 1);
    vector<bool> isVisitedTransposed(verticesCount + 1, 0);
    stack<int> verticesOrder;
    verticesSCC.resize(verticesCount + 1);

    for(size_t edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

        int vertexA,
            vertexB;
        cin >> vertexA >> vertexB;
        graph[vertexA].push_back(vertexB);
        transposedGraph[vertexB].push_back(vertexA);
    }

    //dfs graph
    for(int vertex = 1; vertex <= verticesCount; ++vertex) {

        if(!isVisitedGraph[vertex]) {

            dfsGraph(vertex, graph, isVisitedGraph, verticesOrder);
        }
    }

    //dfs transposed graph
    int sccCount = 0;
    while(!verticesOrder.empty()) {

        int currentVertex = verticesOrder.top();
        verticesOrder.pop();
        if(isVisitedTransposed[currentVertex]) { continue; }

        dfsTransposedGraph(currentVertex, transposedGraph, isVisitedTransposed, sccCount + 1);
        ++sccCount;
    }
    cout << sccCount << '\n';
}

void showColoursSCC(void) {

    for(int vertex = 1; vertex <= verticesCount; ++vertex) {

        cout << verticesSCC[vertex] << ' ';
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    colourSCC();
    showColoursSCC();
}