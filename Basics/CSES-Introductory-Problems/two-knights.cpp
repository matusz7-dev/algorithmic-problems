#include <iostream>
 
using namespace std;
 
long long possibleCombinations(long long integer) {
    return((integer * integer) * (integer * integer -1) / 2 - 4 * (integer - 1) * (integer -2));
}
 
int main() {
    long long maxLength;
    cin >> maxLength;
    for(long long length = 1; length <= maxLength; ++length) {
        cout<<possibleCombinations(length)<<endl;
    }
}
