#include <iostream>
#include <vector>

using namespace std;

const long long modulo = 1e9 + 7;
size_t verticesCount, edgesCount;
vector<vector<int>> graph;
vector<int> value;

// zrobic dpkiem to zadanko

long long countWays(
    size_t currentVertex
    ) {
    
    if(value[currentVertex] != -1) {

        return value[currentVertex];
    }

    long long totalSum = 0LL;

    for(const auto &neighbour : graph[currentVertex]) {

        totalSum = (countWays(neighbour) + totalSum) % modulo;
    }

    value[currentVertex] = totalSum;

    return totalSum;
}

void initailizeTree(void) {

    cin >> verticesCount >> edgesCount;
    graph.resize(verticesCount + 1);
    value.assign(verticesCount + 1, -1);
    value[1] = 1;


    for(size_t edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

        int a, b;
        cin >> a >> b;

        // transposed graph
        graph[b].push_back(a);
    }
    cout << countWays(verticesCount);
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initailizeTree();
}