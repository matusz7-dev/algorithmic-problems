#include <iostream>
#include <string>
#include <vector>

using namespace std;

size_t gridLength;
vector<string> path;
int modulo = 1e9 + 7;

void initialize(void) {

    cin >> gridLength;
    path.resize(gridLength);
    for(size_t row = 0; row < gridLength; ++row) {

        cin >> path[row];
    }
}

void applyModulo(int &number) {

    if(number >= modulo) {
        number = number % modulo;
    }
}

void countPaths(vector<vector<int>> &possiblePaths) {
    if(path[0][0] == '*') {
        cout << 0;
        return;
    }

    for(size_t row = 0; row < gridLength; ++row) {

        for(size_t column = 0; column < gridLength; ++column) {
            
            if(row == 0 && column == 0) {
                possiblePaths[0][0] = 1;
                continue;
            }
            if(path[row][column] == '*') {
                possiblePaths[row][column] = 0;
                continue;
            }
            if(row == 0 && path[0][column]) {
                possiblePaths[0][column] += possiblePaths[0][column - 1];
                applyModulo(possiblePaths[0][column]);
                continue;
            }
            if(column == 0) {
                possiblePaths[row][0] += possiblePaths[row - 1][0];
                applyModulo(possiblePaths[0][column]);
                continue;
            }
            possiblePaths[row][column] = possiblePaths[row - 1][column] + possiblePaths[row][column - 1];
            applyModulo(possiblePaths[row][column]);
        }
    }
    
    cout << possiblePaths[gridLength - 1][gridLength - 1];

}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initialize();
    vector<vector<int>> possiblePaths(gridLength, vector<int>(gridLength, 0));
    countPaths(possiblePaths);


    return EXIT_SUCCESS;
}