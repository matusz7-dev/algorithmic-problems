#include <iostream>
using namespace std;
 
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr);
    //
    size_t sizeOfArray;
    cin >> sizeOfArray;
    long long previousElement, currentElement, movesQuantity = 0;
    cin >> previousElement;
    for(size_t elementIdx = 1; elementIdx < sizeOfArray; ++elementIdx) {
        cin >> currentElement;
        if(currentElement < previousElement) {
            movesQuantity += previousElement - currentElement;
        }
        else {
            previousElement = currentElement;
        }
    }
    cout << movesQuantity;
}