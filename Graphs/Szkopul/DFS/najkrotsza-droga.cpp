#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> board;
size_t columnsCount, rowsCount;

void addNextPoints(pair<int ,int> &currentCoortinates, vector<pair<int, int>> &toBeVisited, vector<vector<int>> &isVisited, vector<vector<int>> &distance) {

    if(currentCoortinates.first - 1 >= 0 && isVisited[currentCoortinates.first - 1][currentCoortinates.second] == 0) {

        if(board[currentCoortinates.first - 1][currentCoortinates.second] == 0) {
            toBeVisited.push_back({currentCoortinates.first - 1, currentCoortinates.second});
            isVisited[currentCoortinates.first - 1][currentCoortinates.second] = 1;

            distance[currentCoortinates.first - 1][currentCoortinates.second] = distance[currentCoortinates.first][currentCoortinates.second] + 1;
        }
    }
    if(currentCoortinates.first + 1 < rowsCount && isVisited[currentCoortinates.first + 1][currentCoortinates.second] == 0) {

        if(board[currentCoortinates.first + 1][currentCoortinates.second] == 0) {
            toBeVisited.push_back({currentCoortinates.first + 1, currentCoortinates.second});
            isVisited[currentCoortinates.first + 1][currentCoortinates.second] = 1;

            distance[currentCoortinates.first + 1][currentCoortinates.second] = distance[currentCoortinates.first][currentCoortinates.second] + 1;
        }
    }
    if(currentCoortinates.second - 1 >= 0 && isVisited[currentCoortinates.first][currentCoortinates.second - 1] == 0) {

        if(board[currentCoortinates.first][currentCoortinates.second - 1] == 0) {
            toBeVisited.push_back({currentCoortinates.first, currentCoortinates.second - 1});
            isVisited[currentCoortinates.first][currentCoortinates.second - 1] = 1;

            distance[currentCoortinates.first][currentCoortinates.second - 1] = distance[currentCoortinates.first][currentCoortinates.second] + 1;
        }
    }
    if(currentCoortinates.second + 1 < columnsCount && isVisited[currentCoortinates.first][currentCoortinates.second + 1] == 0) {
        
        if(board[currentCoortinates.first][currentCoortinates.second + 1] == 0) {
            toBeVisited.push_back({currentCoortinates.first, currentCoortinates.second + 1});
            isVisited[currentCoortinates.first][currentCoortinates.second + 1] = 1;

            distance[currentCoortinates.first][currentCoortinates.second + 1] = distance[currentCoortinates.first][currentCoortinates.second] + 1;
        }
    }
}

void findShortestPath(void) {

    vector<vector<int>> isVisited(rowsCount, vector<int>(columnsCount, 0));

    vector<pair<int, int>> toBeVisited;

    vector<vector<int>> distance(rowsCount, vector<int>(columnsCount, -1));
    distance[0][0] = 0;

    toBeVisited.push_back({0, 0});
    isVisited[0][0] = 1;

    size_t coordinatesIdx = 0;
    while(coordinatesIdx < toBeVisited.size()) {

        pair<int, int> currentCoortinates = {toBeVisited[coordinatesIdx].first, toBeVisited[coordinatesIdx].second};

        if(currentCoortinates.first == rowsCount - 1 && currentCoortinates.second == columnsCount - 1) {
            cout << distance[currentCoortinates.first][currentCoortinates.second];
            return;
        }

        addNextPoints(currentCoortinates, toBeVisited, isVisited, distance);

        ++coordinatesIdx;
    }

    cout << "-1";
}

void initializeBoard(void) {

    cin >> columnsCount >> rowsCount;

    board.resize(rowsCount);
    
    for(size_t rowIdx = 0; rowIdx < rowsCount; ++rowIdx) {

        board[rowIdx].resize(columnsCount);

        for(size_t columnIdx = 0; columnIdx < columnsCount; ++columnIdx) {

            cin >> board[rowIdx][columnIdx];
        }
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initializeBoard();
    findShortestPath();

    return EXIT_SUCCESS;
}