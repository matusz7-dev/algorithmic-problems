#include <iostream>
#include <bitset>
 
using namespace std;
 
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    int n;
    cin >> n;
    for(int rowIdx = 0; rowIdx < n; ++rowIdx) {
 
        for(int colIdx = 0; colIdx < n; ++colIdx) {
            cout << (colIdx ^ rowIdx) << (colIdx == n - 1 ? "" : " ");
        }
        cout << "\n";
    }
}