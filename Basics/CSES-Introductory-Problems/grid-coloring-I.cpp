#include <iostream>
#include <vector>
#include <string>
 
using namespace std;
 
char letters[] = {'A', 'B', 'C', 'D'};
 
int rightIdx(string currentString, string lastCreatedString, string newString, int charIdx, int row) {
    vector<int> isAvaible{0, 0, 0, 0};
    isAvaible[currentString[charIdx] - 'A'] = 1;
    if(row > 0) {
        isAvaible[lastCreatedString[charIdx] - 'A'] = 1;
    }
    if(charIdx > 0 ) {
        isAvaible[newString[charIdx - 1] - 'A'] = 1;
    }
    for(int idx = 0; idx < 4; ++idx) {
        if(isAvaible[idx] == 0) {
            return idx;
        }
    }
 
 
}
 
string createString(string currentString, string lastCreatedString, int row) {
    
    string newString = "";
 
    for(size_t charIdx = 0; charIdx < lastCreatedString.length(); ++charIdx) { 
        int newIdx = rightIdx(currentString, lastCreatedString, newString, charIdx, row);
        newString += letters[newIdx];
    }
 
    return newString;
}
 
void showStrings(vector<string> ourStrings) {
    string lastCreatedString = ourStrings[0];
 
    for(size_t row = 0; row < ourStrings.size(); ++row) {
        string curString = createString(ourStrings[row], lastCreatedString, row);
        cout << curString << "\n";
        lastCreatedString = curString;
    }
}
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    int stringCount;
    int stringLength;
    cin >> stringCount >> stringLength;
    vector<string> ourStrings(stringCount);
 
    for(size_t row = 0; row < stringCount; ++row) {
        cin >> ourStrings[row];
    }
 
    showStrings(ourStrings);
}