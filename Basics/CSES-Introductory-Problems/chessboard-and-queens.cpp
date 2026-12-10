#include <iostream>
#include <string>
#include <vector>
 
using namespace std;
 
vector<bool> columns(8,false);
vector<bool> diag1(15,false);
vector<bool> diag2(15,false);
 
int combinations = 0;
 
void searchingChessBoard(vector<string> &chessBoard, int row) {
    if(row == 8) {
        ++combinations;
        return;
    }
 
    for(int columnIdx = 0; columnIdx < 8; ++columnIdx) {
        if(chessBoard[row][columnIdx] != '.' || columns[columnIdx] == true || diag1[row + columnIdx] == true || diag2[row - columnIdx + 7] == true) {
            continue;
        }
        columns[columnIdx] = true;
        diag1[row + columnIdx] = true;
        diag2[row - columnIdx + 7] = true;
 
        searchingChessBoard(chessBoard, row + 1);
 
        columns[columnIdx] = false;
        diag1[row + columnIdx] = false;
        diag2[row - columnIdx + 7] = false;
    }
}
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    vector<string> chessBoard(8);
    for(size_t idx = 0; idx < 8; ++idx) {
        cin >> chessBoard[idx];
    }
    searchingChessBoard(chessBoard, 0);
    cout << combinations;
 
}