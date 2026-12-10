#include <iostream>

using namespace std;
 
void printEvenNumbers(long long maxNumber) {
    int currentNumber = 2;
    while(currentNumber <= maxNumber)
    {
        cout << currentNumber << " ";
        currentNumber += 2;
    }
}
 
void printOddNumbers(long long maxNumber) {
    int currentNumber = 1;
    while(currentNumber <= maxNumber)
    {
        cout<<currentNumber<<" ";
        currentNumber+=2;
    }
}
 
 
int main(void)
{
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr);
    //
    long long lastTerm;
    cin>>lastTerm;
    if( lastTerm==2 || lastTerm==3 )
    {
        cout<<"NO SOLUTION";
        return EXIT_SUCCESS;
    }
    printEvenNumbers(lastTerm);
    printOddNumbers(lastTerm);
 
}