#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Compartment {

    int left, right;

    bool operator < (const Compartment & others) const {

        return left < others.left;
    }
};

struct Vertex {

    int maxValue, lazy;
};

int daysCount, compartmentsCount;
vector<vector<Compartment>> days;
vector<int> coorditanes;
vector<Vertex> rangeTree;
long long base = 1;
int rangesCount = 0;

vector<int> answers;

int getIdx(int time) {
    return int(lower_bound(coorditanes.begin(), coorditanes.end(), time) - coorditanes.begin());
}

void push(size_t vertex) {

    int currentLazy = rangeTree[vertex].lazy;
    if(currentLazy == -1) {
        return;
    }

    auto &childLeft = rangeTree[2 * vertex];
    auto &childRight = rangeTree[2 * vertex + 1];

    childLeft.lazy = currentLazy;
    childLeft.maxValue = currentLazy;

    childRight.lazy = currentLazy;
    childRight.maxValue = currentLazy;

    rangeTree[vertex].lazy = -1;
}

void updateTree(
    size_t vertex,
    size_t leftNode,
    size_t rightNode,
    size_t leftUpdate,
    size_t rightUpdate,
    int newValue
) {
    if(leftNode > rightUpdate || rightNode < leftUpdate) {

        return;
    }
    if(leftNode >= leftUpdate && rightNode <= rightUpdate) {

        rangeTree[vertex].maxValue = newValue;
        rangeTree[vertex].lazy = newValue;
        return;
    }

    push(vertex);
    
    size_t mid = leftNode + (rightNode - leftNode) / 2;

    updateTree(2 * vertex, leftNode, mid, leftUpdate, rightUpdate, newValue);
    updateTree(2 * vertex + 1, mid + 1, rightNode, leftUpdate, rightUpdate, newValue);
    
    rangeTree[vertex].maxValue = max(
        rangeTree[2 * vertex].maxValue,
        rangeTree[2 * vertex + 1].maxValue
    );
}

void handleUpdates(void) {

    for(size_t dayIdx = daysCount + 1; dayIdx-- > 1;) {

        if(days[dayIdx].empty()) {

            updateTree(1, 0, base - 1, 0, base - 1, dayIdx - 1);
            continue;
        }

        sort(days[dayIdx].begin(), days[dayIdx].end());

        int previousEnd = 0;
        for(const auto &range : days[dayIdx]) {

            int leftNode = getIdx(range.left);
            int rightNode = getIdx(range.right);

            if(previousEnd < leftNode) {

                updateTree(1, 0, base - 1, previousEnd, leftNode - 1, dayIdx - 1);
            }
            previousEnd = rightNode;
        }
        if(previousEnd < base) {

            updateTree(1, 0, base - 1, previousEnd, base - 1, dayIdx - 1);
        }
        answers[dayIdx] = rangeTree[1].maxValue - dayIdx + 1;
    }
}

void queryAnswers(void) {

    handleUpdates();
    for(size_t dayIdx = 1; dayIdx <= daysCount; ++dayIdx) {

        cout << answers[dayIdx] << '\n';
    }
}

void initialize(void) {

    cin >> daysCount >> compartmentsCount;
    days.resize(daysCount + 1);
    answers.resize(daysCount + 1);
    coorditanes.reserve(2 * compartmentsCount + 2);
    coorditanes.push_back(0);
    coorditanes.push_back(86400000);

    for(size_t cordIdx = 0; cordIdx < compartmentsCount; ++cordIdx) {

        int day, x, y;
        cin >> day >> x >> y;

        days[day].push_back({x, y});
        coorditanes.push_back(x);
        coorditanes.push_back(y);
    }
    sort(coorditanes.begin(), coorditanes.end());
    coorditanes.erase(unique(coorditanes.begin(), coorditanes.end()), coorditanes.end());

    rangesCount = (int)(coorditanes.size() - 1);

    while(base < rangesCount) {

        base <<= 1;
    }

    rangeTree.assign(2 * base, {daysCount, -1});
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initialize();
    queryAnswers();

}