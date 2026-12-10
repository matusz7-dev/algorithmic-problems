#include <iostream>
#include <vector>
#include <cstdlib>

using namespace std;

size_t queriesCount, numbersCount, levelsCount = 0;
long long maxExponential = 1;
vector<long long> tree;

void updateElement(size_t vertex, size_t nodeLeft, size_t nodeRight, size_t targetIdx, long long newValue) {

    if(nodeLeft == nodeRight) {

        tree[vertex] = newValue;
        return;
    }

    size_t mid = nodeLeft + (nodeRight - nodeLeft) / 2;

    if(targetIdx <= mid) {

        updateElement(vertex * 2, nodeLeft, mid, targetIdx, newValue);
    }
    else {

        updateElement(vertex * 2 + 1, mid + 1, nodeRight, targetIdx, newValue);
    }

    tree[vertex] = tree[vertex * 2] + tree[vertex * 2 + 1];
}

long long calculateQuery(size_t vertex, size_t nodeLeft, size_t nodeRight, size_t queryLeft, size_t queryRight) {
    //1 Nie mają częsci wspólnej
    if(queryRight < nodeLeft || queryLeft > nodeRight) {

        return 0;
    }

    // Jeżeli przedział miesci się w zapytaniu
    if(queryLeft <= nodeLeft && nodeRight <= queryRight) {

        return tree[vertex];
    }

    size_t mid = nodeLeft + (nodeRight - nodeLeft) / 2;
    long long leftSum = calculateQuery(vertex * 2, nodeLeft, mid, queryLeft, queryRight);
    long long rightSum = calculateQuery(vertex * 2 + 1, mid + 1, nodeRight, queryLeft, queryRight);

    return leftSum + rightSum;
}

void handleQueries(void) {

    cout << "\nEnter queries count\n";
    cin >> queriesCount;

    for(size_t queryIdx = 0; queryIdx < queriesCount; ++queryIdx) {

        size_t queryLeft, queryRight;
        cout << "\nEnter range [left right]:\n";
        cin >> queryLeft >> queryRight;
        --queryLeft;
        --queryRight;

        long long result = calculateQuery(1, 0, maxExponential - 1, queryLeft, queryRight);
        cout << "Sum [" << queryLeft + 1 << " " << queryRight + 1 << "] = " << result << "\n";

        cout << "\nDo you want to update element ?\n" << "1 -- YES\n" << "2 -- NO\n";
        int decision;
        if(cin >> decision && decision == 1) {

            system("cls");
            cout << "Enter [targetIdx newValue]\n";
            size_t targetIdx;
            long long newValue;
            cin >> targetIdx >> newValue;
            updateElement(1, 0, maxExponential - 1, targetIdx - 1, newValue);
        }
        system("cls");
    }
}

void initializeTree(void) {

    for(size_t numberIdx = 0; numberIdx < numbersCount; ++numberIdx) {

        cout << "\nEnter number " << (numberIdx + 1) << ":\n";
        cin >> tree[numberIdx + maxExponential];
        system("cls");
    }

    for(size_t numberIdx = maxExponential; numberIdx-- > 1;) {

        tree[numberIdx] = tree[numberIdx * 2] + tree[(numberIdx * 2) + 1];
    }
}

void initialize(void) {

    cout << "\nEnter numbers count: \n";
    cin >> numbersCount;
    system("cls");
    
    while((1 << levelsCount) < numbersCount) {

        ++levelsCount;
    }
    maxExponential = 1LL << levelsCount;

    tree.assign(maxExponential * 2 + 1, 0);
    
    initializeTree();

}

int main(void) {

    initialize();
    handleQueries();

    return EXIT_SUCCESS;
}