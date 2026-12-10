#include <iostream>
#include <string>
#include <vector>
#include <climits>
#include <algorithm>
 
using namespace std;
 
long long bestDiff = LLONG_MAX;
 
void minimalDifference(vector<long long> &applesWeight, long long &weightSum, long long &currentSum, size_t startIdx, long long expectedSum) {
 
    long long otherSum = weightSum - currentSum;
    long long currentDiff = abs(currentSum - otherSum);
 
    if(currentDiff < bestDiff) {
        bestDiff = currentDiff;
    }
 
    if(currentSum >= weightSum) {
        return;
    }
 
    for(size_t weightIdx = startIdx; weightIdx < applesWeight.size(); ++weightIdx) {
        currentSum += applesWeight[weightIdx];
 
        minimalDifference(applesWeight, weightSum, currentSum, weightIdx + 1, expectedSum);
 
        currentSum -= applesWeight[weightIdx];
    }
}
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    int applesCount;
    cin >> applesCount;
    vector<long long> applesWeight(applesCount);
    long long weightSum = 0LL;
 
    for(size_t weightIdx = 0; weightIdx < applesCount; ++weightIdx) {
        cin >> applesWeight[weightIdx];
        weightSum += applesWeight[weightIdx];
    }
 
    sort(applesWeight.begin(), applesWeight.end());
    vector<int> isUsed(applesWeight.size(), 0);
    long long expectedSum = weightSum / 2;
    long long currentSum = 0;
    minimalDifference(applesWeight, weightSum, currentSum, 0, expectedSum);
    cout << bestDiff;
 
}