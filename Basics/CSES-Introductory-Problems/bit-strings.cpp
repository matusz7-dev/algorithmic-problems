#include <iostream>
 
using namespace std;
 
long long expFunction(long long power, long long modulo) {
    long long currentPower=1;
    long long number = 2;
    while(currentPower < power) {
        if(number >= modulo) {
            number -= modulo;
        }
        number *= 2 ;
        ++currentPower;
    }
    if(number >= modulo) {
            number -= modulo;
        }
    return number;
}
 
 
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    long long integer;
    cin>>integer;
    long long currentModulo = 1000000007LL;
    cout<<expFunction(integer, currentModulo);
}