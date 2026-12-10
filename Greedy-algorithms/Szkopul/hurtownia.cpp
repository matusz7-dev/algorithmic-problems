#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector<long long> morningSupplies;
vector<long long> clientsOrders;
size_t daysCount;

priority_queue<long long> optimalOrders;

void optimizeOrders(const long long dailiyOrder, long long &currentSupply) {

    currentSupply += optimalOrders.top() - dailiyOrder;
    optimalOrders.pop();
    optimalOrders.push(dailiyOrder);
}

long long findOptimalOrdersCount(void) {

    long long currentSupply = 0;

    for(size_t day = 0; day < daysCount; ++day) {

        long long dailySupply = morningSupplies[day],
            dailyOrder = clientsOrders[day];
        
        currentSupply += dailySupply;

        if(dailyOrder <= currentSupply) {

            optimalOrders.push(dailyOrder);
            currentSupply -= dailyOrder;
            continue;
        }

        if(optimalOrders.empty() || dailyOrder >= optimalOrders.top()) {

            continue;
        }
        
        optimizeOrders(dailyOrder, currentSupply);

    }
    return (optimalOrders.size()); 
}

void initializeOrders(void) {

    cin >> daysCount;
    morningSupplies.resize(daysCount);
    clientsOrders.resize(daysCount);
    
    for(size_t day = 0; day < daysCount; ++day) {

        cin >> morningSupplies[day];
    }
    for(size_t day = 0; day < daysCount; ++day) {

        cin >> clientsOrders[day];
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initializeOrders();
    cout << findOptimalOrdersCount();
}