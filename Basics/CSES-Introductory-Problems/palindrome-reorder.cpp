#include <iostream>
#include <vector>
#include <string>
 
using namespace std;
 
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    string characters;
    cin >> characters;
    size_t charactersQuantity = characters.length();
    vector<int> charactersVector(26, 0);
 
    for(size_t characterIdx = 0; characterIdx < charactersQuantity; ++characterIdx) {
        ++charactersVector[characters[characterIdx] - 'A'];
    }
 
    int oddSums = 0;
    size_t oddIdx;
    for(size_t idx = 0; idx < 26; ++idx) {
        if(charactersVector[idx] % 2 == 1) {
            ++oddSums;
            oddIdx = idx;
        }
    }
 
    if(oddSums > 1) {
        cout << "NO SOLUTION";
    }
    else if(oddSums == 1) {
        for(size_t idx = 0; idx < 26; ++idx) {
            char letter = idx + 'A';
            for(int iterator = 0; iterator < charactersVector[idx] / 2; ++iterator) {
                cout << letter;
            }
        }
 
        char letter = oddIdx + 'A';
        cout << letter;
 
        for(size_t idx = 26; idx-- > 0; ) {
            char letter = idx + 'A';
            for(int iterator = 0; iterator < charactersVector[idx] / 2; ++iterator) {
                cout << letter;
            }
        }
    }
    else {
        for(size_t idx = 0; idx < 26; ++idx) {
            char letter = idx + 'A';
            for(int iterator = 0; iterator < charactersVector[idx] / 2; ++iterator) {
                cout << letter;
            }
        }
 
        for(size_t idx = 26; idx-- > 0; ) {
            char letter = idx + 'A';
            for(int iterator = 0; iterator < charactersVector[idx] / 2; ++iterator) {
                cout << letter;
            }
        }
    }
 
}