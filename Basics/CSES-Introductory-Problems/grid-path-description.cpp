#include <iostream>
#include <vector>
#include <string>

using namespace std;

string path;
int pathsCount = 0;

const int dx[] = {1, -1, 0, 0};
const int dy[] = {0, 0, -1, 1};
const char movesChar[] = {'D', 'U', 'L', 'R'};

void searchPaths(int curX, int curY, int pathLength, vector<vector<int>> &isUsed) {
    if(curX == 7 && curY == 1 && pathLength == 48) {
        ++pathsCount;
        return;
    }

    if(pathLength == 48) {
        return;
    }
    if(curX == 7 && curY == 1) {
        return;
    }

    if ((isUsed[curX][curY - 1] == 1 && isUsed[curX][curY + 1] == 1 && isUsed[curX - 1][curY] == 0 && isUsed[curX + 1][curY] == 0) ||
        (isUsed[curX - 1][curY] == 1 && isUsed[curX + 1][curY] == 1 && isUsed[curX][curY - 1] == 0 && isUsed[curX][curY + 1] == 0)) {
        return;
    }

    isUsed[curX][curY] = 1;

    char currentMove = path[pathLength];
    
    for(size_t idx = 0; idx < 4; ++idx) {

        if(currentMove != '?' && currentMove != movesChar[idx]) {
            continue;
        }

        int newX = curX + dx[idx];
        int newY = curY + dy[idx];

        if(isUsed[newX][newY] == 0) {
            searchPaths(newX, newY, pathLength + 1, isUsed);
        }

    }
    isUsed[curX][curY] = 0;

}

int main(void) {

    ios_base::sync_with_stdio(0);
    cin.tie(nullptr);
    //
    
    cin >> path;
    vector<vector<int>> isUsed(7 + 2, vector<int>(7 + 2, 0));

    for(size_t idx = 0; idx < 9; ++idx) {
        isUsed[0][idx] = 1;
        isUsed[8][idx] = 1;
        isUsed[idx][0] = 1;
        isUsed[idx][8] = 1;
    }

    searchPaths(1, 1, 0, isUsed);

    cout << pathsCount;
}