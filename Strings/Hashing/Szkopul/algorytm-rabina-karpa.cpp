#include <iostream>
#include <string>

using namespace std;

size_t dataCount;
long long modulo = 1e9 + 7LL, base = 127LL;

void initialize() {

    cin >> dataCount;
}

long long hashString(string &string1) {

    long long hashedString = 0;

    for(size_t idx = 0; idx < string1.length(); ++idx) {

        hashedString = (hashedString * base + string1[idx]) % modulo;
    }

    return hashedString % modulo;
}

long long powerFunction(long long &base, size_t power) {

    long long powerResult = 1;
    long long base1 = base;

    while(power > 0) {

        if(power % 2 == 1) {

            powerResult = (powerResult * base1) % modulo;
        }

        base1 = base1 * base1 % modulo;
        power >>= 1;

    }

    return powerResult;
}

void showPositionsOfSubString(size_t &subStringSize, string &subString, string &mainString) {

    if(mainString.size() < subStringSize) {
        return;
    }

    long long hashedSubString = hashString(subString);
    string caseString = mainString.substr(0, subStringSize);
    long long hashedCase = hashString(caseString);
    if(hashedCase == hashedSubString) { cout << 0 << "\n"; }

    long long highestPower = powerFunction(base, subStringSize - 1);

    for(size_t characterIdx = 1; characterIdx <= mainString.length() - subStringSize; ++characterIdx) {

        long long translation = hashedCase - (highestPower * mainString[characterIdx - 1]) % modulo;

        if(translation < 0) {
            while(translation < 0) {
                translation += modulo;
            }
        }

        hashedCase = (translation * base + mainString[characterIdx + subStringSize - 1]) % modulo;

        if(hashedCase == hashedSubString) {

            cout << characterIdx << "\n";
        }

    }

}

void solveProblem(void) {

    for(size_t dataSeries = 0; dataSeries < dataCount; ++dataSeries) {

        size_t subStringSize;
        cin >> subStringSize;

        string subString, mainString;
        cin >> subString >> mainString;  

        showPositionsOfSubString(subStringSize, subString, mainString);
    }

}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initialize();
    solveProblem();


    return EXIT_SUCCESS;
}