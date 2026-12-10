#include <iostream>
#include <vector>
#include <stdlib.h>

using namespace std;

struct Vertex {

    long long sum;
    long long delta;
};

size_t numbersCount;
long long base = 1;
vector<Vertex> rangeTree;

void showTree(void) {

    int p = 1;
    for(int i = 1; i<2*base; i++) {
        cout<<rangeTree[i].sum<<"["<<rangeTree[i].delta<<"] ";
        if(p == i) {
            cout<<endl;
            p = 2*p+1;
        }
    } 
}

void push(size_t vertex, size_t leftNode, size_t rightNode, long long value) {

    if(value == 0) {
        return;
    }

    long long range = (rightNode - leftNode + 1) / 2;

    rangeTree[2 * vertex].sum += value * range;
    rangeTree[2 * vertex].delta += value;

    rangeTree[2 * vertex + 1].delta += value;
    rangeTree[2 * vertex + 1].sum += value * range;

    rangeTree[vertex].delta = 0;
}

void updateRange(size_t vertex, size_t leftNode, size_t rightNode, size_t leftUpdate, size_t rightUpdate, long long value) {

    if(leftNode > rightUpdate || rightNode < leftUpdate) {

        return;
    }

    if(leftNode >= leftUpdate && rightNode <= rightUpdate) {

        rangeTree[vertex].sum += value * (rightNode - leftNode + 1);
        rangeTree[vertex].delta += value;
        return;
    }

    push(vertex, leftNode, rightNode, rangeTree[vertex].delta);
    size_t mid = leftNode + (rightNode - leftNode) / 2;

    updateRange(2 * vertex, leftNode, mid, leftUpdate, rightUpdate, value);
    updateRange(2 * vertex + 1, mid + 1, rightNode, leftUpdate, rightUpdate, value);

    rangeTree[vertex].sum = rangeTree[2 * vertex].sum + rangeTree[2 * vertex + 1].sum;
}

void handleUpdate(void) {

    size_t leftUpdate, rightUpdate;
    long long sum;
    cout << "Enter [left_index, right_index, sum] index in range (1, " << base << ")\n";
    cin >> leftUpdate >> rightUpdate >> sum;
    system("cls");
    --leftUpdate;
    --rightUpdate;

    updateRange(1, 0, base - 1, leftUpdate, rightUpdate, sum);
}

long long calculateQuery(size_t vertex, size_t leftNode, size_t rightNode, size_t leftUpdate, size_t rightUpdate) {

    if(leftNode > rightUpdate || rightNode < leftUpdate) {

        return 0LL;
    }

    if(leftNode >= leftUpdate && rightNode <= rightUpdate) {

        return rangeTree[vertex].sum;
    }
    push(vertex, leftNode, rightNode, rangeTree[vertex].delta);

    size_t mid = leftNode + (rightNode - leftNode) / 2;
    return(calculateQuery(2 * vertex, leftNode, mid, leftUpdate, rightUpdate) + 
        calculateQuery(2 * vertex + 1, mid + 1, rightNode, leftUpdate, rightUpdate)    
    );
}

void handleQuery(void) {

    size_t leftUpdate, rightUpdate;
    cout << "Enter [left_index, right_index] index in range (1, " << base << ")\n";
    cin >> leftUpdate >> rightUpdate;
    system("cls");
    --leftUpdate;
    --rightUpdate;

    cout << "Sum : " << calculateQuery(1, 0, base - 1, leftUpdate, rightUpdate) << '\n';
}

void handleActions(void) {

    size_t actionsCount;
    cout << "Enter actions count\n";
    cin >> actionsCount;
    system("cls");

    for(size_t actionIdx = 0; actionIdx < actionsCount; ++actionIdx) {

        int action;
        cout << "Enter action\nUpdate---1\nQuery---2\n";
        cin >> action;
        system("cls");

        if(action == 1) {

            handleUpdate();
            showTree();
            continue;
        }

        handleQuery();
        showTree();
    }
}

void initializeRangeTree(void) {

    cout << "Enter numbers count\n";
    cin >> numbersCount;
    system("cls");

    while(base < numbersCount) {

        base <<= 1;
    }
    rangeTree.assign(2 * base, {0, 0});

    for(size_t numberIdx = 0; numberIdx < numbersCount; ++numberIdx) {

        long long currentNumber;
        cout << "Enter " << numberIdx + 1 << " number\n";
        cin >> currentNumber;
        system("cls");
        rangeTree[base + numberIdx].sum = currentNumber;
    }

    for(size_t vertex = base; vertex-- > 1;) {

        rangeTree[vertex].sum = rangeTree[vertex * 2].sum + rangeTree[vertex * 2 + 1].sum;
    }
}

int main(void) {

    initializeRangeTree();
    handleActions();
}