#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
 
using namespace std;
 
vector<string> sets;
 
void createSets(vector<char> &letters, vector<int> &isUsed, string &set, int targetLength) {
    if(set.size() == targetLength) {
        sets.push_back(set);
        return;
    }
 
    for(size_t letterIdx = 0; letterIdx < letters.size(); ++letterIdx) {
        if(isUsed[letterIdx] == 1) {
            continue;
        }
 
        if(letterIdx > 0 && letters[letterIdx] == letters[letterIdx - 1] && !isUsed[letterIdx - 1]) {
            continue;
        }
        
        set += letters[letterIdx];
        isUsed[letterIdx] = 1;
        createSets(letters, isUsed, set, targetLength);
 
        set.pop_back();
        isUsed[letterIdx] = 0;
    }
}
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    string text;
    cin >> text;
    vector<char> letters;
 
    for(size_t characterIdx = 0; characterIdx < text.size(); ++characterIdx) {
        letters.push_back(text[characterIdx]);
    }
 
    sort(letters.begin(), letters.end());
 
    vector<int> isUsed(letters.size(), 0);
    string set = "";
    createSets(letters, isUsed, set, letters.size());
 
    sort(sets.begin(), sets.end());
 
    cout << sets.size() << "\n";
    for(size_t setIdx = 0; setIdx < sets.size(); ++setIdx) {
        cout << sets[setIdx] << "\n";
    }
 
    return EXIT_SUCCESS;
}