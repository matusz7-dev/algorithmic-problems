#include <iostream>
#include <vector>
 
 
using namespace std;
 
 
int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr);
    //
    long long numberOfElements;
    cin>>numberOfElements;
    long long sumOfSet=(numberOfElements+1)*numberOfElements/2;
    if(sumOfSet%2==1)
    {
        cout<<"NO";
        return EXIT_SUCCESS;
    }
    long long expectedSum=sumOfSet/2;
    long long actualSum=expectedSum;
    vector<int>isInFirstSet(numberOfElements+1,0);
    long long numOfElementsInFirstSet=0;
    for(long long element=numberOfElements;element>0;--element)
    {
        if(actualSum>=element)
        {
            isInFirstSet[element]=1;
            actualSum -= element;
            ++numOfElementsInFirstSet;
        }
    }
    if(numOfElementsInFirstSet==numberOfElements)
    {
        cout<<"NO";
        return EXIT_SUCCESS;
    }
    //Set1
    cout<<"YES\n"<<numOfElementsInFirstSet<<"\n";
    for(long long idx=1;idx<=numberOfElements;++idx)
    {
        if(isInFirstSet[idx]==1)
            cout<<idx<<" ";
    }
    cout<<"\n"<<numberOfElements-numOfElementsInFirstSet<<"\n";
    for(long long idx=1;idx<=numberOfElements;++idx)
    {
        if(isInFirstSet[idx]==0)
            cout<<idx<<" ";
    }
    return EXIT_SUCCESS;
}