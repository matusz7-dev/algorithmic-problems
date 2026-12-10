#include <iostream>
#include <vector>
 
using namespace std;
 
const int dx[] = {-2, -2, -1, -1, 1, 1, 2, 2};
const int dy[] = {-1, 1, -2, 2, -2, 2, -1, 1};
 
void bfs(vector<vector<int>> &moves, int chessboardSize) {
 
    vector<pair<int, int>> queue;
    moves[0][0] = 0;
    queue.push_back({0, 0});
    int currentElement = 0;
 
    while(currentElement < queue.size()) {
 
        pair<int, int> current = queue[currentElement];
        ++currentElement;
        int x = current.first;
        int y = current.second;
 
        for(size_t moveIdx = 0; moveIdx < 8; ++moveIdx) {
            int nx = x + dx[moveIdx];
            int ny = y + dy[moveIdx];
            if(nx < 0 || ny < 0 || nx >= moves.size() || ny >= moves.size()) {
                continue;
            }
            if(moves[nx][ny] == -1) {
                queue.push_back({nx, ny});
                moves[nx][ny] = moves[x][y] + 1;
            }
        }
    }
 
}
 
void showBoard(vector<vector<int>> &moves) {
    for(size_t row = 0; row < moves.size(); ++row) {
        for(size_t col = 0; col < moves.size(); ++ col) {
            cout << moves[row][col] << " ";
        }
        cout << "\n";
    }
}
 
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    int chessboardSize;
    cin >> chessboardSize;
 
    vector<vector<int>> moves(chessboardSize, vector<int>(chessboardSize, -1));
    vector<vector<pair<int,int>>> queue;
    int move;
 
    bfs(moves, chessboardSize);
 
    showBoard(moves);
    
}