#include <iostream>
#include <vector>
#include <queue>

using namespace std;

size_t verticesCount, edgesCount;
priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> vertexQueue;
vector<long long> verticesValues;
vector<vector<pair<long long, int>>> graph;


long long countShortestTime(void) {

    vertexQueue.push({0LL, 1});

    while(!vertexQueue.empty()) {

        const pair<long long, int> currentPair = vertexQueue.top();
        vertexQueue.pop();
        const long long currentValue = currentPair.first;
        const int currentVertex = currentPair.second;

        if(currentValue > verticesValues[currentVertex]) {
            continue;
        }

        if(currentVertex == verticesCount) {

            return currentValue;
        }

        for(const auto &neighbourVertex : graph[currentVertex]) {

            const long long newValue = neighbourVertex.first;
            const int newVertex = neighbourVertex.second;
            if(verticesValues[newVertex] != -1 && verticesValues[newVertex] <= verticesValues[currentVertex] + newValue) {

                continue;
            }

            verticesValues[newVertex] = verticesValues[currentVertex] + newValue;
            vertexQueue.push({verticesValues[newVertex], newVertex});
        }
    }
    return -1;
}

void initializeGraph(void) {

    cin >> verticesCount >> edgesCount;
    graph.resize(verticesCount + 1);
    verticesValues.resize(verticesCount + 1, -1);
    verticesValues[1] = 0;

    for(size_t iterator = 0; iterator < edgesCount; ++iterator) {

        int currentVertex, desiredVertex;
        long long value;
        cin >> currentVertex >> desiredVertex >> value;
        graph[currentVertex].push_back({value, desiredVertex});
        graph[desiredVertex].push_back({value, currentVertex});
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initializeGraph();
    cout << countShortestTime();
}