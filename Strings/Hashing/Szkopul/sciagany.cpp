#include <iostream>
#include <string>

using namespace std;

size_t stringsCount;
long long modulo = 1e9 + 7LL;
long long hashedKey = 0LL;
int baseValue = 127;
long long poweredBase = 1LL;
string keyWord;


void powerFunction(void) {

    int power = keyWord.length() - 1;
    long long currentBase = baseValue;
    while(power > 0) {
        
        if(power % 2 == 1) {

            poweredBase = poweredBase * currentBase % modulo;
        }
        
        currentBase = currentBase * currentBase % modulo;
        power /= 2;
    }
    
}

long long hashString(string &key) {

    long long currentHashValue = 0;
    for(size_t charIdx = 0; charIdx < key.length(); ++charIdx) {

        currentHashValue = currentHashValue * baseValue % modulo + (key[charIdx] - 'A' + 1);
        currentHashValue %= modulo;
    }
    return currentHashValue;
}


void initialize(void) {

    cin >> stringsCount;
    cin >> keyWord;
    hashedKey = hashString(keyWord);
    powerFunction();
}

void showIsCopy(string &currentString) {

    if(currentString.length() < keyWord.length()) {
        cout << "NIE\n";
        return;
    }

    string checkedString = currentString.substr(0, keyWord.length());
    long long currentHash = hashString(checkedString);
    
    if(currentHash == hashedKey) {

        cout << "TAK\n";
        return;
    }

    for(size_t charIdx = keyWord.length(); charIdx < currentString.length(); ++charIdx) {

        currentHash = currentHash - poweredBase * (currentString[charIdx - keyWord.length()] - 'A' + 1) % modulo;
        currentHash = currentHash * baseValue + (currentString[charIdx] - 'A' + 1);
        currentHash %= modulo;

        while(currentHash < 0) {

            currentHash += modulo;
        }
        
        if(currentHash == hashedKey) {

            cout << "TAK\n";
            return;
        }
    }

    cout << "NIE\n";
}

void solveProblem(void) {

    string currentString;
    for(size_t idx = 0; idx < stringsCount; ++idx) {

        cin >> currentString;
        showIsCopy(currentString);
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initialize();
    solveProblem();
}