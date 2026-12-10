#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Section {

    int maxHeight, lazyHeight;
};

size_t platformLength, blocksCount;
long long base = 1;
vector<Section> rangeTree;

void push(size_t vertex) {

    if(rangeTree[vertex].lazyHeight == -1) {
        return;
    }
    size_t leftChild = 2 * vertex,
        rightChild = 2 * vertex + 1;
    
        rangeTree[leftChild].lazyHeight = rangeTree[vertex].lazyHeight;
        rangeTree[leftChild].maxHeight = rangeTree[vertex].lazyHeight;

        rangeTree[rightChild].lazyHeight = rangeTree[vertex].lazyHeight;
        rangeTree[rightChild].maxHeight = rangeTree[vertex].lazyHeight;

        rangeTree[vertex].lazyHeight = -1;
}

int findMaxHeight(size_t vertex, size_t leftNode, size_t rightNode, size_t leftUpdate, size_t rightUpdate) {

    if(leftNode > rightUpdate || rightNode < leftUpdate) {

        return 0;
    }
    if(leftNode >= leftUpdate && rightNode <= rightUpdate) {

        return rangeTree[vertex].maxHeight;
    }

    push(vertex);

    size_t mid = leftNode + (rightNode - leftNode) / 2;
    return max(
        findMaxHeight(2 * vertex, leftNode, mid, leftUpdate, rightUpdate),
        findMaxHeight(2 * vertex + 1, mid + 1, rightNode, leftUpdate, rightUpdate)
    );
}

void updateTree(size_t vertex, size_t leftNode, size_t rightNode, size_t leftUpdate, size_t rightUpdate, int newHeight) {

    if(leftNode > rightUpdate || rightNode < leftUpdate) {

        return;
    }
    if(leftNode >= leftUpdate && rightNode <= rightUpdate) {

        rangeTree[vertex].maxHeight = newHeight;
        rangeTree[vertex].lazyHeight = newHeight;
        return;
    }

    push(vertex);

    size_t mid = leftNode + (rightNode - leftNode) / 2;

    updateTree(2 * vertex, leftNode, mid, leftUpdate, rightUpdate, newHeight);
    updateTree( 2 * vertex + 1, mid + 1, rightNode, leftUpdate, rightUpdate, newHeight);

    rangeTree[vertex].maxHeight = max(
        rangeTree[2 * vertex].maxHeight,
        rangeTree[2 * vertex + 1].maxHeight
    );
}

void handleUpdates(void) {

    for(size_t updateIdx = 0; updateIdx < blocksCount; ++updateIdx) {

        int startingPoint, blockLength;
        cin >> blockLength >> startingPoint;

        int maxHeight = findMaxHeight(1, 0, base - 1, startingPoint, startingPoint + blockLength - 1);
        updateTree(1, 0, base - 1, startingPoint, startingPoint + blockLength - 1, maxHeight + 1);
    }
}

void intializeTree(void) {

    cin >> platformLength >> blocksCount;
    while(base < platformLength) {

        base <<= 1;
    }
    rangeTree.assign(2 * base, {0, -1});
    handleUpdates();

    cout << findMaxHeight(1, 0, base - 1, 0, base - 1);
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    intializeTree();
}