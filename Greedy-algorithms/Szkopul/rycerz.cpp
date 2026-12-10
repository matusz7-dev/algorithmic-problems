#include <iostream>
#include <queue>
#include <vector>

using namespace std;

priority_queue<int, vector<int>, greater<int>> dragonValues;

struct Cell {

    int type;
    int value;
};

int countSum(void) {

    int sum = 0;
    while(!dragonValues.empty()) {

        sum += dragonValues.top();
        dragonValues.pop();
    }

    return sum;
}


void makeMove(int type, int value) {

    if(type == 1) {

        dragonValues.push(value);
        return;
    }

    while(dragonValues.size() >= value) {

        dragonValues.pop();
    }

}

void findOptimalPath(void) {

    size_t cellsCount;
    cin >> cellsCount;

    for(size_t cellIdx = cellsCount; cellIdx-- > 0;) {

        Cell currentCell;
        cin >> currentCell.type >> currentCell.value;

        if(cellIdx == 0) {

            if(dragonValues.size() < currentCell.value) {

                cout << "-1";
                return;
            }

            break;
        }

        makeMove(currentCell.type, currentCell.value);

    }

    cout << countSum();
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    findOptimalPath();

    return EXIT_SUCCESS;
}