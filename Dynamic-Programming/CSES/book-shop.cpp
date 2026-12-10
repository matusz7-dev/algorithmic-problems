#include <iostream>
#include <vector>

using namespace std;

int booksCount, maxPrice;
vector<int> booksPrices;
vector<int> booksPages;

void initializeBooks(void) {

    cin >> booksCount >> maxPrice;
    booksPrices.resize(booksCount);
    booksPages.resize(booksCount);

    for(size_t bookIdx = 0; bookIdx < booksCount; ++bookIdx) {

        cin >> booksPrices[bookIdx];
    }

    for(size_t bookIdx = 0; bookIdx < booksCount; ++bookIdx) {

        cin >> booksPages[bookIdx];
    }
}

void countMaxPages(void) {

    vector<int> shopList(maxPrice + 1, 0);

    for(size_t bookIdx = 0; bookIdx < booksCount; ++bookIdx) {

        int currentPrice = booksPrices[bookIdx];
        int currentPages = booksPages[bookIdx];

        for(size_t price = shopList.size(); price-- > currentPrice;) {

            if(shopList[price - currentPrice] + currentPages > shopList[price]) {

                shopList[price] = shopList[price - currentPrice] + currentPages;
            }
        }
    }
    
    cout << shopList[maxPrice];
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    initializeBooks();
    countMaxPages();

    return EXIT_SUCCESS;
}