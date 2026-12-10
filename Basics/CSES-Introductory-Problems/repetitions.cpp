#include <iostream>
#include <string>
using namespace std;
 
long long longestRepetition(string &text)
{
    long long maxRepetition = 1;
    size_t textSize = text.size();
    //Zaczynamy od 2 
    long long currentRepetition = 1;
    for(size_t charIdx = 1;charIdx < textSize; ++charIdx)
    {
        if(text[charIdx - 1] != text[charIdx])
        {
            if(currentRepetition > maxRepetition)
                maxRepetition = currentRepetition;
            
            currentRepetition = 0;
        }
        ++currentRepetition;
    }
 
    if(currentRepetition > maxRepetition && text[textSize - 2] == text[textSize - 1])
    {
        maxRepetition = currentRepetition;
    }
    return maxRepetition;
}
 
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr);
    //
    string dnaFragment;
    cin >> dnaFragment;
    cout << longestRepetition(dnaFragment);
}