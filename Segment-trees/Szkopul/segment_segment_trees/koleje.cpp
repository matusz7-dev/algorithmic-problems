#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Platform {

    // Miminum is equalt to amount of passangers that we are able to carry on a specific range
    int minimum, carriedPasagers;
};
size_t citiesCount, queriesCount;
int seatsAmount;
long long base = 1;
vector<Platform> rangeTree;

void push(
    size_t vertex
    ) {

    int deltaSpace = rangeTree[vertex].carriedPasagers;
    if(deltaSpace == 0 || vertex >= base) {
        
        return;
    }
    size_t leftChild = 2 * vertex;
    size_t rightChild = 2 * vertex + 1;

    rangeTree[leftChild].minimum -= deltaSpace;
    rangeTree[leftChild].carriedPasagers += deltaSpace;

    rangeTree[rightChild].minimum -= deltaSpace;
    rangeTree[rightChild].carriedPasagers += deltaSpace;

    rangeTree[vertex].carriedPasagers = 0;
}

void updateTree(
    size_t vertex,
    size_t leftNode,
    size_t rightNode,
    size_t leftQuery,
    size_t rightQuery, 
    int passagersCount
    ) {

        if(leftNode > rightQuery || rightNode < leftQuery) {
            return;
        }
        if(leftNode >= leftQuery && rightNode <= rightQuery) {

            rangeTree[vertex].carriedPasagers += passagersCount;
            rangeTree[vertex].minimum -= passagersCount;
            return;
        }
        push(vertex);

        size_t mid = leftNode + (rightNode - leftNode) / 2;

        updateTree(2 * vertex, leftNode, mid, leftQuery, rightQuery, passagersCount);
        updateTree(2 * vertex + 1, mid + 1, rightNode, leftQuery, rightQuery, passagersCount);

        rangeTree[vertex].minimum = min(
            rangeTree[2 * vertex].minimum,
            rangeTree[2 * vertex + 1].minimum
        );
}


int queryMinimum(
    size_t vertex, 
    size_t leftNode, 
    size_t rightNode, 
    size_t leftQuery, 
    size_t rightQuery) {

    if(leftNode > rightQuery || rightNode < leftQuery) {

        return INT_MAX;
    }
    if(leftNode >= leftQuery && rightNode <= rightQuery) {

        return rangeTree[vertex].minimum;
    }

    push(vertex);
    size_t mid = leftNode + (rightNode - leftNode) / 2;

    return min(
        queryMinimum(2 * vertex, leftNode, mid, leftQuery, rightQuery),
        queryMinimum(2 * vertex + 1, mid + 1, rightNode, leftQuery, rightQuery)
    );
}

void handleQueries(void) {

    for(size_t queryIdx = 0; queryIdx < queriesCount; ++queryIdx) {

        size_t startingPlatform, endPlatform, passagersCount;
        cin >> startingPlatform >> endPlatform >> passagersCount;
        --startingPlatform;
        endPlatform -= 2;

        int maxPassagersToCarry = queryMinimum(1, 0, base - 1, startingPlatform, endPlatform);

        if(maxPassagersToCarry >= passagersCount) {

            cout << "T\n";
            updateTree(1, 0, base - 1, startingPlatform, endPlatform, passagersCount);
        }
        else {

            cout << "N\n";
        }
    }
}

void initializeTree(void) {

    cin >> citiesCount >> seatsAmount >> queriesCount;
    while(base < citiesCount) {

        base <<= 1;
    }
    rangeTree.assign(2 * base, {seatsAmount, 0});
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initializeTree();
    handleQueries();

}