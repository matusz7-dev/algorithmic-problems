#include <iostream>
 
using namespace std;
 
long long factorialFunction(long long &integer, int modulo) {
 
    long long fiveQuantity = 0;
    while(integer >= modulo) {
        fiveQuantity += integer/modulo;
        integer /= modulo;
    }
    return fiveQuantity;
}
 
 
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    long long integer;
    cin >> integer;
    cout << factorialFunction(integer, 5);
}