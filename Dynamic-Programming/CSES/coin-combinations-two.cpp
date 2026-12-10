#include <iostream>
#include <vector>

using namespace std;


int desiredSum;
vector<int> coins;
size_t coinsCount;
int modulo = 1e9 + 7;

void initializeCoins(void) {

    cin >> coinsCount >> desiredSum;
    coins.resize(coinsCount);

    for(size_t coinIdx = 0; coinIdx < coinsCount; ++coinIdx) {
        cin >> coins[coinIdx];
    }
}

void countPossibilites(vector<int> &sumPossibilities) {

    sumPossibilities[0] = 1;

    for(size_t coinIdx = 0; coinIdx < coinsCount; ++coinIdx) {

        int currentCoin = coins[coinIdx];

        for(int currentSum = 0; currentSum <= desiredSum; ++currentSum) {

            if(currentSum + currentCoin > desiredSum) {
                continue;
            }

            if(sumPossibilities[currentSum] == 0) {
                continue;
            }
            sumPossibilities[currentSum] = sumPossibilities[currentSum] % modulo;

            sumPossibilities[currentSum + currentCoin] += sumPossibilities[currentSum];

            sumPossibilities[currentSum + currentCoin] = sumPossibilities[currentSum + currentCoin] % modulo;
        }
    }

    cout << sumPossibilities[desiredSum];
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initializeCoins();
    vector<int> sumPossibilites(desiredSum + 1, 0);
    countPossibilites(sumPossibilites);
}