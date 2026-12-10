#include <iostream>
 
using namespace std;
 
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr);
    //
    long long number;
    cin >> number;
    while(number != 1)
    {
        cout << number << " ";
        if(number % 2 == 1)
        {
            number = number * 3 +1;
        }
        else
        {
            number /= 2;
        }
    }
    cout << "1";
}