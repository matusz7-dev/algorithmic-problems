#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Advantage {

    int company;
    int advantage;
};

size_t verticesCount, queriesCount;
long long base = 1;
vector<Advantage> rangeTree;
vector<vector<int>> companiesPackage;

Advantage findCopmanies(size_t vertex, size_t nodeLeft, size_t nodeRight, size_t queryLeft, size_t queryRight) {

    if(nodeLeft > queryRight || nodeRight < queryLeft) {
        
        return {0, 0};
    }
    if(nodeLeft >= queryLeft && nodeRight <= queryRight) {

        return rangeTree[vertex];
    }

    size_t mid = nodeLeft + (nodeRight - nodeLeft) / 2;

    const auto leftChild = findCopmanies(2 * vertex, nodeLeft, mid, queryLeft, queryRight);
    const auto rightChild = findCopmanies(2 * vertex + 1, mid + 1, nodeRight, queryLeft, queryRight);

    if(leftChild.company == rightChild.company) {

        return {leftChild.company, leftChild.advantage + rightChild.advantage};
    }
    if(leftChild.advantage == rightChild.advantage) {

        return {0, 0};
    }
    if(leftChild.advantage > rightChild.advantage) {

        return {leftChild.company, leftChild.advantage - rightChild.advantage};
    }
    return {rightChild.company, rightChild.advantage - leftChild.advantage};
}

void checkIsDominant(const Advantage currentCompany, size_t leftQuery, size_t rightQuery) {

    int company = currentCompany.company;
    int advantage = currentCompany.advantage;

    if(company == 0 || advantage == 0) {

        cout << "0\n";
        return;
    }
    auto leftIdx = lower_bound(companiesPackage[company].begin(), companiesPackage[company].end(), leftQuery);
    auto rightIdx = upper_bound(companiesPackage[company].begin(), companiesPackage[company].end(), rightQuery);
    long long length = rightIdx - leftIdx;

    if(2 * length > rightQuery - leftQuery + 1) {

        cout << company << '\n';
        return;
    }

    cout << "0\n";
}

void handleQueries(void) {

    for(size_t queryIdx = 0; queryIdx < queriesCount; ++queryIdx) {

        size_t queryLeft, queryRight;
        cin >> queryLeft >> queryRight;
        --queryLeft;
        --queryRight;

        checkIsDominant(findCopmanies(1, 0, base - 1, queryLeft, queryRight), queryLeft, queryRight);
    }
}

void initializeTree(void) {

    cin >> verticesCount >> queriesCount;
    while(base < verticesCount) {

        base <<= 1;
    }
    rangeTree.assign(2 * base, {0, 0});
    companiesPackage.resize(verticesCount + 1);

    for(size_t vertexIdx = 0; vertexIdx < verticesCount; ++vertexIdx) {

        cin >> rangeTree[base + vertexIdx].company;
        rangeTree[base + vertexIdx].advantage = 1;
        companiesPackage[rangeTree[base + vertexIdx].company].push_back(vertexIdx);
    }

    //tree basis
    for(size_t vertexIdx = base; vertexIdx-- > 1;) {

        int firmLeft = rangeTree[2 * vertexIdx].company,
            firmRight = rangeTree[2 * vertexIdx + 1].company;

        if(firmLeft == firmRight) {

            rangeTree[vertexIdx].advantage = rangeTree[2 * vertexIdx].advantage + rangeTree[2 * vertexIdx + 1].advantage;
            rangeTree[vertexIdx].company = firmLeft;
            continue;
        }

        if(rangeTree[2 * vertexIdx].advantage == rangeTree[2 * vertexIdx + 1].advantage) {

            rangeTree[vertexIdx].company = 0;
            rangeTree[vertexIdx].advantage = 0;
            continue;
        }

        if(rangeTree[2 * vertexIdx].advantage > rangeTree[2 * vertexIdx + 1].advantage) {

            rangeTree[vertexIdx].company = firmLeft;
            rangeTree[vertexIdx].advantage = rangeTree[2 * vertexIdx].advantage - rangeTree[2 * vertexIdx + 1].advantage;
            continue;
        }

        rangeTree[vertexIdx].company = firmRight;
        rangeTree[vertexIdx].advantage = rangeTree[2 * vertexIdx + 1].advantage - rangeTree[2 * vertexIdx].advantage;
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initializeTree();
    handleQueries();

}