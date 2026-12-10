#include <iostream>
#include <vector>
#include <queue>

using namespace std;

size_t verticlesCount, edgesCount;

priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> edgesQueue;
vector<long long> verticlesValues;
vector<vector<pair<long long, int>>> graph;

long long findShortestCost(void) {

    edgesQueue.push({0, 1});
    
    while(!edgesQueue.empty()) {

        const pair<long long, int> currentEdge = edgesQueue.top();
        edgesQueue.pop();
        
        if(currentEdge.second == verticlesCount) {

            return currentEdge.first;
        }

        if(currentEdge.first > verticlesValues[currentEdge.second]) {
            
            continue;
        }

        for(auto &neighbours : graph[currentEdge.second]) {

            long long newCost = currentEdge.first + neighbours.first;
            
            if(verticlesValues[neighbours.second] == -1 || newCost < verticlesValues[neighbours.second]) {

                verticlesValues[neighbours.second] = newCost;
                edgesQueue.push({newCost, neighbours.second});
            }
        }
    }

    if(verticlesValues[verticlesCount] == -1) {
        return -1;
    }

    return 0LL;
}

void initializeGraph(void) {

    cin >> verticlesCount >> edgesCount;
    verticlesValues.resize(verticlesCount + 1, -1);
    verticlesValues[1] = 0;
    graph.resize(verticlesCount + 1);


    for(size_t edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

        int currentVertex, destitationVertex;
        long long value;
        cin >> currentVertex >> destitationVertex >> value;

        graph[currentVertex].push_back({value, destitationVertex});
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initializeGraph();
    cout << findShortestCost();

    return EXIT_SUCCESS;
}