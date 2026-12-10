#include <iostream>
#include <vector>

using namespace std;

//Pierwsza liczba z pary, to wyraz poczatkowy ciagu, a druga to reszta ciagu
vector<pair<long long, long long>> tree;
size_t numbersCount, actionsCount;
long long maxExponential = 1;

long long queryNumber(size_t targetIdx) {

    size_t vertex = maxExponential + targetIdx;
    long long sumA = 0, sumS = 0;
    
    while(vertex > 1) {

        sumA += tree[vertex].first;
        sumS += tree[vertex].second;

        vertex >>= 1;
    }

    return (long long)(sumA + sumS * (long long)(targetIdx));
}

void updateTree(size_t vertex, size_t leftNode, size_t rightNode, size_t leftUpdate, size_t rightUpdate, int a, int s) {

    if(leftNode > rightUpdate || rightNode < leftUpdate) {

        return;
    }
    
    if(leftUpdate <= leftNode && rightNode <= rightUpdate) {

        tree[vertex].first += (long long)(a - leftUpdate * s);
        tree[vertex].second += (long long)(s);
        return;
    }

    size_t mid = leftNode + (rightNode - leftNode) / 2;
    updateTree(2 * vertex, leftNode, mid, leftUpdate, rightUpdate, a, s);
    updateTree(2 * vertex + 1, mid + 1, rightNode, leftUpdate, rightUpdate, a, s);
}

void handleActions(void) {

    for(size_t actionIdx = 0; actionIdx < actionsCount; ++actionIdx) {

        int action;
        cin >> action;
        if(action == 1) {

            size_t targetIdx;
            cin >> targetIdx;
            --targetIdx;
            cout << queryNumber(targetIdx) << '\n';

            continue;
        }
        size_t leftUpdate, rightUpdate;
        int a, s;
        cin >> leftUpdate >> rightUpdate >> a >> s;
        --leftUpdate;
        --rightUpdate;
        updateTree(1, 0, maxExponential - 1, leftUpdate, rightUpdate, a, s);
    }
}

void initializeTree(void) {

    cin >> numbersCount >> actionsCount;

    while(maxExponential < numbersCount) {

        maxExponential <<= 1;
    }

    tree.assign(2 * maxExponential, {0, 0});

    for(size_t numberIdx = 0; numberIdx < numbersCount; ++numberIdx) {

        cin >> tree[numberIdx + maxExponential].first;
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initializeTree();
    handleActions();

    return EXIT_SUCCESS;
}