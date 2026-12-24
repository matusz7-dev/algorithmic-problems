#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

using namespace std;

int sccCount = 0;
vector<int> verticesSCC;
vector<long long> sccValues;
vector<vector<int>> sccGraph;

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

void dfsTransposed(
    int vertex,
    vector<vector<int>> &tGraph,
    vector<bool> &isVisitedT,
    int sccId,
    long long &sccValue,
    vector<long long> &verticesValues
) {

    if(isVisitedT[vertex]) { return; }
    isVisitedT[vertex] = 1;

    for(const auto &neighbour : tGraph[vertex]) {

        if(!isVisitedT[neighbour]) {

            dfsTransposed(neighbour, tGraph, isVisitedT, sccId, sccValue, verticesValues);
        }
    }
    sccValue += verticesValues[vertex];
    verticesSCC[vertex] = sccId;
}

void initializeSCCGraph(void) {

    int verticesCount, edgesCount;
    cin >> verticesCount >> edgesCount;

    vector<vector<int>> graph(verticesCount + 1);
    vector<bool> isVisitedGraph(verticesCount + 1, 0);
    vector<vector<int>> transposedGraph(verticesCount + 1);
    vector<bool> isVisitedTransposed(verticesCount + 1, 0);
    verticesSCC.resize(verticesCount + 1);
    vector<long long> verticesValue(verticesCount + 1);

    for(int vertexIdx = 1; vertexIdx <= verticesCount; ++vertexIdx) {

        cin >> verticesValue[vertexIdx];
    }

    for(int edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

        int vertexA, vertexB;
        cin >> vertexA >> vertexB;

        graph[vertexA].push_back(vertexB);
        transposedGraph[vertexB].push_back(vertexA);
    }

    // dfs graph
    stack<int> verticesOrder;
    for(int vertex = 1; vertex <= verticesCount; ++vertex) {

        if(!isVisitedGraph[vertex]) {

            dfsGraph(vertex, graph, isVisitedGraph, verticesOrder);
        }
    }
    // dfs transosed graph -> create sccValues;
    while(!verticesOrder.empty()) {

        int currentVertex = verticesOrder.top();
        verticesOrder.pop();

        if(isVisitedTransposed[currentVertex]) { continue; }
        long long sccValue = 0;

        dfsTransposed(currentVertex, transposedGraph, isVisitedTransposed, sccCount, sccValue, verticesValue);
        ++sccCount;
        sccValues.push_back(sccValue);
    }

    // creating scc graph
    sccGraph.resize(sccCount);
    for(int vertex = 1; vertex <= verticesCount; ++vertex) {

        int sccA = verticesSCC[vertex];
        for(const int &neighbour : graph[vertex]) {

            int sccB = verticesSCC[neighbour];

            if(sccA == sccB) {
                continue;
            }

            sccGraph[sccA].push_back(sccB);
        }
    }
    for(int scc = 0; scc < sccCount; ++scc) {

        sort(sccGraph[scc].begin(), sccGraph[scc].end());
        sccGraph[scc].erase(unique(sccGraph[scc].begin(), sccGraph[scc].end()), sccGraph[scc].end());
    }
}

void sccPathFinder(
    int sccVertex,
    vector<long long> &pathValues,
    int previousScc,
    long long &maxValue
) {

    long long currentVertexValue = sccValues[sccVertex];
    long long previousValue = pathValues[previousScc];
    if(previousValue + currentVertexValue <= pathValues[sccVertex]) { return; }

    pathValues[sccVertex] = previousValue + currentVertexValue;

    for(const auto &neighbour : sccGraph[sccVertex]) {

        sccPathFinder(neighbour, pathValues, sccVertex, maxValue);
    }

    if(maxValue < pathValues[sccVertex]) {

        maxValue = pathValues[sccVertex];
    }
}

void findOptimalSCCPath(void) {

    //We can begin finding optimal path
    vector<long long> pathValues(sccCount, 0LL);
    long long maxValue = 0;
    pathValues.push_back(0LL);
    
    for(int scc = 0; scc < sccCount; ++scc) {

        if(pathValues[scc] != 0) { continue; }
        
        long long currentMaxValue = 0;
        sccPathFinder(scc, pathValues, pathValues.size() - 1, currentMaxValue);
        if(currentMaxValue > maxValue) {

            maxValue = currentMaxValue;
        }
    }
    cout << maxValue;
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initializeSCCGraph();
    findOptimalSCCPath();
}