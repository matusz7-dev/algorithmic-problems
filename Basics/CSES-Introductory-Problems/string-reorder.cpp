#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
 
using namespace std;
 
 
class StringReorder {
 
    private:

        int maxLetterIdx = 0;
 
        void findMaxLetter() {
 
            maxLetterIdx = 0;
            int actualMax = letters[0];
 
            for(size_t idx = 1; idx < 26; ++idx) {

                if(actualMax < letters[idx]) {
                    actualMax = letters[idx];
                    maxLetterIdx = idx;
                }
            }
        }
 
    char fillLetter(size_t &remainingSize, string &sortedText, int curIdx) {
 
        for(size_t letterIdx = 0; letterIdx < 26; ++letterIdx) {
 
            if(letters[letterIdx] == 0) {
                continue;
            }
 
            if(curIdx > 0 && sortedText[curIdx - 1] == 'A' + letterIdx) {
                continue;
            }
 
 
            --letters[letterIdx];
            --remainingSize;
 
            findMaxLetter();
 
            int maxCount = letters[maxLetterIdx];
 
 
            if(letters[letterIdx] == maxCount && maxCount == (remainingSize + 1) / 2) {
                
                return 'A' + letterIdx;
            }
            else {
 
                if(maxCount <= (remainingSize + 1) / 2) {
                    return 'A' + letterIdx;
                }
            }
 
            ++letters[letterIdx];
            ++remainingSize;
        }
 
    }
 
    public:
 
        int letters[26] = {0};
        string text;
 
        void getText() {

            cin >> text;
        }
 
        void sortLetters(string text) {

            for(size_t idx = 0; idx < text.length(); ++idx) {
                ++letters[text[idx] - 'A'];
            }
        }
        
        
 
        void createText() {

            string sortedText;
            sortedText.resize(text.size());
 
            size_t remainingSize = text.size();
 
            for(size_t idx = 0; idx < text.size(); ++idx) {
 
                findMaxLetter();
                if(letters[maxLetterIdx] > (remainingSize + 1) / 2) {
                    cout << "-1";
                    return;
                }
 
                sortedText[idx] = fillLetter(remainingSize, sortedText, idx);
                
            }
            
            cout << sortedText;
        }
 
};
 
int main() {
    // Szybkie wejście/wyjście
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    StringReorder letters1;
 
    letters1.getText();
    letters1.sortLetters(letters1.text);
    letters1.createText();
 
}