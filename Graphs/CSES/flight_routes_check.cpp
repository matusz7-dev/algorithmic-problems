#include <iostream>
#include <vector>
#include <stack>

using namespace std;

size_t verticesCount, edgesCount;
vector<vector<int>> graph;
vector<int> isVisitedGraph;
vector<vector<int>> transposedGraph;
vector<int> isVisitedTransposedGraph;
stack<int> graphOrder;
vector<int> graphSCC;

vector<vector<int>> allGraphsSCC;

void dfsGraph(size_t vertex) {

    if(isVisitedGraph[vertex] != - 1) {

        return;
    }

    isVisitedGraph[vertex] = 1;

    for(const auto &neighbour : graph[vertex]) {

        dfsGraph(neighbour);
    }

    graphOrder.push(vertex);
}

void dfsTransposedGraph(size_t vertex) {

    if(isVisitedTransposedGraph[vertex] != -1) {
        return;
    }

    isVisitedTransposedGraph[vertex] = 1;

    for(const auto &neighbour : transposedGraph[vertex]) {

        dfsTransposedGraph(neighbour);
    }
    
    graphSCC.push_back(vertex);
}

void findSCC(void) {

    for(size_t vertex = 1; vertex < verticesCount + 1; ++vertex) {

        if(isVisitedGraph[vertex] != -1) {
            continue;
        }
        dfsGraph(vertex);
    }

    while(!graphOrder.empty()) {

        
        size_t currentVertex = graphOrder.top();
        graphOrder.pop();

        if(isVisitedTransposedGraph[currentVertex] != -1) {
            continue;
        }

        dfsTransposedGraph(currentVertex);
        allGraphsSCC.push_back(graphSCC);
        graphSCC.clear();

        if(allGraphsSCC.size() > 1) {
            cout << "NO\n";
            cout << allGraphsSCC[1][0] << ' ' << allGraphsSCC[0][0];
            return;
        }
    }

    cout << "YES";
}

void initalizeGraphs(void) {

    cin >> verticesCount >> edgesCount;
    graph.resize(verticesCount + 1);
    isVisitedGraph.assign(verticesCount + 1, - 1);
    transposedGraph.resize(verticesCount + 1);
    isVisitedTransposedGraph.assign(verticesCount + 1, -1);

    for(size_t edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

        int a, b;
        cin >> a >> b;

        graph[a].push_back(b);
        transposedGraph[b].push_back(a);
    }

}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initalizeGraphs();
    findSCC();
}