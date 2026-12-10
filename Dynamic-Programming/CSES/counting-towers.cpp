#include <iostream>
#include <vector>

using namespace std;

size_t testsCount;
int modulo = 1e9 + 7;

vector<long long> towersSingleEnded(1e6 + 1LL, 0LL);
vector<long long> towersConnetedEnded(1e6 + 1LL, 0LL);


void countCombinations(void) {

    towersSingleEnded[1] = 1;
    towersConnetedEnded[1] = 1;
    for(size_t currentHeight = 2; currentHeight <= 1e6; ++currentHeight) {

        towersSingleEnded[currentHeight] = (4 * towersSingleEnded[currentHeight - 1] + towersConnetedEnded[currentHeight - 1]) % modulo;

        towersConnetedEnded[currentHeight] = (2 * towersConnetedEnded[currentHeight - 1] + towersSingleEnded[currentHeight - 1]) % modulo;

    }
}

void initialize(void) {
    
    cin >> testsCount;

    int maxHeight;
    countCombinations();

    for(size_t idx = 0; idx < testsCount; ++idx) {

        cin >> maxHeight;
        cout << (towersConnetedEnded[maxHeight] + towersSingleEnded[maxHeight]) % modulo << "\n";
    }

}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initialize();

    return EXIT_SUCCESS;
}