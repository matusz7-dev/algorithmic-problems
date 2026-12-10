#include <iostream>
#include <string>
#include <vector>
 
using namespace std;
 
vector<vector<int>> movesSequence(0, vector<int>(2));
long long moves = 0;
 
void towerOfHanoi(int diskQuantity, int first, int support, int third) {
    if(diskQuantity == 1) {
        movesSequence.push_back({first,third});
        ++moves;
        return;
    }
 
 
    towerOfHanoi((diskQuantity - 1), first, third, support);
 
    movesSequence.push_back({first,third});
    ++moves;
 
    towerOfHanoi((diskQuantity - 1), support, first, third);
}
 
void showMoves(void) {
    cout << moves << "\n";
    for(size_t idx = 0; idx < movesSequence.size(); ++idx) {
        cout << movesSequence[idx][0] << " " << movesSequence[idx][1] << "\n";
    }
}
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    int disksQuantity;
    cin >> disksQuantity;
    towerOfHanoi(disksQuantity, 1, 2, 3);
    showMoves();
}