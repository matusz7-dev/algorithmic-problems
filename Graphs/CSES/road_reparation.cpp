#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Vertex{

    long long value;
    int neighbour,
        currentVertex;
    
    bool operator < (const Vertex &others) const {

        if(value != others.value) {
            
            return value < others.value;
        }
        if(neighbour != others.neighbour) {
            
            return neighbour < others.neighbour;
        }
        return currentVertex < others.currentVertex;
    }
};

size_t verticesCount, edgesCount;

class DSU {

    private:
        vector<int> parents;
        vector<int> sizes;
    public:

        DSU() {

            parents.resize(verticesCount + 1);
            for(size_t parentIdx = 0; parentIdx <= verticesCount; ++parentIdx) {

                parents[parentIdx] = parentIdx;
            }
            sizes.assign(verticesCount + 1, 1);
        }

        int findParent(int number) {

            if(number == parents[number]) {return number;}

            parents[number] = findParent(parents[number]);

            return parents[number];
        }

        bool unite(int vertexA, int vertexB) {

            int parentA = findParent(vertexA),
                parentB = findParent(vertexB);
            if(parentA == parentB) {return false;}

            if(sizes[parentA] < sizes[parentB]) {

                swap(parentA, parentB);
            }

            parents[parentB] = parentA;
            sizes[parentA] += sizes[parentB];
            return true;
        }
};

vector<Vertex> edges;


void initializeGraph(void) {

    cin >> verticesCount >> edgesCount;
    edges.resize(edgesCount);


    for(size_t edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

        int vertexA,
            vertexB;
        long long value;
        cin >> vertexA >> vertexB >> value;
        edges[edgeIdx] = {value, vertexB, vertexA};
    }
    sort(edges.begin(), edges.end());

    DSU mstDSU;

    long long mstCost = 0;
    int mstSize = 0;

    for(const auto &currentEdge : edges) {

        if(mstDSU.unite(currentEdge.neighbour, currentEdge.currentVertex)) {

            mstCost += currentEdge.value;
            mstSize += 1;
        }
    }

    if(mstSize < verticesCount - 1) {
        cout << "IMPOSSIBLE";
        return;
    }
    cout << mstCost;
}


int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initializeGraph();

}