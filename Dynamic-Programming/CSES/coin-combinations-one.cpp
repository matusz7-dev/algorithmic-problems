#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<int> coins;

const int modulo = 1e9 + 7LL;

int getCoins() {

    size_t coinsCount;
    int desiredSum;
    cin >> coinsCount >> desiredSum;
    coins.resize(coinsCount);

    for(size_t coinIdx = 0; coinIdx < coinsCount; ++coinIdx) {

        cin >> coins[coinIdx];
    }
    sort(coins.begin(), coins.end());
    return desiredSum;
}

void countCombinations(vector<int> &possibleSums, int &desiredSum) {
    
    possibleSums[0] = 1LL;

    for(size_t currentSum = 1; currentSum <= desiredSum; ++currentSum) {

        for(size_t coinIdx = 0; coinIdx < coins.size(); ++coinIdx) {

            int currentCoin = coins[coinIdx];
            if(currentSum < currentCoin) {
                break;
            }

            possibleSums[currentSum] += possibleSums[currentSum - currentCoin];
            possibleSums[currentSum] = possibleSums[currentSum] % modulo;

        }
    }

    cout << possibleSums[desiredSum];
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    int desiredSum;
    desiredSum = getCoins();
    vector<int> possibleSums(desiredSum + 1, 0LL);
    countCombinations(possibleSums, desiredSum);

}