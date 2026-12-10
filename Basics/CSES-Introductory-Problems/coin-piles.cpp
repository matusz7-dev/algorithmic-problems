#include <iostream>
 
using namespace std;
 
void isEfficient(long long a, long long b) {
 
    if(2 * min(a, b) < max(a, b)) {
        cout << "NO\n";
    }
    else if((a + b) % 3 == 0) {
        cout << "YES\n";
    }
    else {
        cout << "NO\n";
    }
}
 
int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    size_t testQuantity;
    cin >> testQuantity;
    long long a, b;
    for(size_t idx=0; idx < testQuantity; ++idx) {
 
        cin >> a >> b;
        isEfficient(a, b);
    }
}