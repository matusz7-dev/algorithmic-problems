#include <iostream>
#include <string>
#include <bitset>
 
using namespace std;
 
void generateGrayCode(int &bitsQuantity) {
    int totalCodes = 1 << bitsQuantity;
    for(int iterator = 0; iterator < totalCodes; ++iterator) {
        int gray = iterator ^ (iterator >> 1);
 
        string binary = bitset<16>(gray).to_string();
        cout << binary.substr(16 - bitsQuantity) << "\n";
    }
}
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    int bitsQuantity;
    cin >> bitsQuantity;
    generateGrayCode(bitsQuantity);
}