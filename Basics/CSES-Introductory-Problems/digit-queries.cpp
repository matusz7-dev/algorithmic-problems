#include <iostream>
#include <string>
#include <vector>
 
using namespace std;
 
 
long long whichNumber(long long idx) {
    long long currentMax = 9LL;
    long long digitsCount = 2LL;
    long long currentInterval = 90;
    long long startingNumber = 10;
    long long currentIdx = idx - 9;
 
    while(currentIdx > currentInterval * digitsCount) {
        currentIdx -= currentInterval * digitsCount;
 
        ++digitsCount;
        currentInterval *= 10;
        startingNumber *= 10;
        
 
    }
 
    long long actualNumber = startingNumber + (currentIdx - 1) / digitsCount;
    long long lastIdx = (currentIdx - 1) % digitsCount;
    string numberString = to_string(actualNumber);
    return numberString[lastIdx] - '0';
    
}
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    int queriesCount;
    cin >> queriesCount;
 
    long long currentIdx;
 
    for(size_t idx = 0; idx < queriesCount; ++idx) {
        
        cin >> currentIdx;
 
        if(currentIdx <= 9) {
            cout << currentIdx << "\n";
            continue;
        }
        cout << whichNumber(currentIdx) << "\n";
 
    }
 
}