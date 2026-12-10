#include <iostream>
#include <vector>

using namespace std;

size_t arraySize;
int upperBound;
vector<int> incompleteArray;
int modulo = 1e9 + 7;

void initialize(void) {

    cin >> arraySize >> upperBound;
    ++arraySize;
    incompleteArray.resize(arraySize);
    for(size_t idx = 1; idx < arraySize; ++idx) {

        cin >> incompleteArray[idx];
    }
}

void calculateArrays(void) {

    vector<vector<int>> subArrays(arraySize + 1, vector<int>(upperBound + 1, 0));

    if(incompleteArray[1] == 0) {
        for(int value = 1; value <= upperBound; ++value) {
            subArrays[1][value] = 1;
        }
    }
    else {

        subArrays[1][incompleteArray[1]] = 1;
    }

    for(size_t elementIdx = 2; elementIdx < arraySize; ++elementIdx) {

        int currentElement = incompleteArray[elementIdx];
        for(int value = 1; value <= upperBound; ++value) {

            if(currentElement != 0 && value != currentElement) {
                subArrays[elementIdx][value] = 0;
                continue;
            }

            
            int currentSum = (subArrays[elementIdx - 1][value - 1]) % modulo;
            currentSum = (currentSum + subArrays[elementIdx - 1][value]) % modulo;
            if(value + 1 <= upperBound) {
                currentSum = (currentSum + subArrays[elementIdx - 1][value + 1]) % modulo;

            }
            subArrays[elementIdx][value] = currentSum;

        }
    }

    int wholeSum = 0;
    for(size_t value = 1; value <= upperBound; ++value) {

        wholeSum = (wholeSum + subArrays[arraySize - 1][value]) % modulo;
    }
    cout << wholeSum;

}


int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initialize();
    calculateArrays();

    return EXIT_SUCCESS;
}