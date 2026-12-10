#include <iostream>
#include <vector>

using namespace std;

void getCoins(vector<int> &coins) {

    for(size_t idx = 0; idx < coins.size(); ++idx) {
        cin >> coins[idx];
    }
}

void countPossibilities(vector<int> &coins, vector<int> &sums) {

    for(size_t coinIdx = 0; coinIdx < coins.size(); ++coinIdx) {
        int curCoin = coins[coinIdx];

        if(curCoin >= sums.size()) {
            continue;
        }
        sums[curCoin] = 1;
        
        for(size_t number = 1; number < sums.size(); ++number) {
            if(number + curCoin >= sums.size()) {
                break;
            }

            if(sums[number + curCoin] > sums[number] + 1) {
                sums[number + curCoin] = sums[number] + 1;
            }

        }
    }
}

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    int coinsCount, desiredSum;
    cin >> coinsCount >> desiredSum;
    vector<int> coins(coinsCount);
    getCoins(coins);
    vector<int> sums(desiredSum + 1, 1e6 + 1);
    countPossibilities(coins, sums);

    if(sums[desiredSum] == 1e6 + 1) {
        cout << "-1";
    }
    else {
        cout << sums[desiredSum];
    }

    return EXIT_SUCCESS;
}