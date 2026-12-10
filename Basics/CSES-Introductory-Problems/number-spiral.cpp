#include <iostream>
 
using namespace std;
 
int main()
{
    int numberOfTests;
    cin >> numberOfTests;
    long long y,x;
    
    for(int i = 0; i < numberOfTests; ++i) 
    {
        cin >> y >> x;
 
        if(y>=x)
        {
            if(y%2==1)
            {
                cout<<(y-1)*(y-1)+x;
            }
            else
            {
                cout<<1 + (y*y)-x;
            }
        }
        else
        {
            if(x%2==1)
            {
                cout<<1+(x*x)-y;
            }
            else
            {
                cout<<(x-1)*(x-1)+y;
            }
        }
        cout<<endl;
    }
 
}