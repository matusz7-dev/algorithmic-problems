#include <iostream>
 
using namespace std;
 
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr);
    //
    long long sumOfN;
    long long n;
    cin >> n;
    sumOfN = (n + 1) * n / 2;
    long long element;
    for(size_t turn = 0;turn < n - 1; ++turn)
    {
        cin >> element;
        sumOfN -= element;
    }
    cout << sumOfN;
}