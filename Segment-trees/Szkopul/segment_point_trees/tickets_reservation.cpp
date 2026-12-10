#include <iostream>
#include <vector>
#include <cstdlib>

using namespace std;

size_t seatsCount, queriesCount;
long long maxExponential = 1;
vector<long long> seatsReservations;
vector<long long> tree;

void updateTree(size_t vertex, size_t nodeLeft, size_t nodeRight, size_t updateLeft, size_t updateRight, long long updatedValue) {

    // Czesc wsposlna sie wywalila po drodze bolsnej meki przez trudy zyciowe
    if (nodeRight < updateLeft || nodeLeft > updateRight) {
        return;
    }
    //2 Zawira się całość
    if(updateLeft <= nodeLeft && updateRight >= nodeRight) {

        tree[vertex] += updatedValue;
        return;
    }

    size_t mid = nodeLeft + (nodeRight - nodeLeft) / 2;
    updateTree(vertex * 2, nodeLeft, mid, updateLeft, updateRight, updatedValue);
    updateTree(vertex * 2 + 1, mid + 1, nodeRight, updateLeft, updateRight, updatedValue);
}

void handleUpdates(void) {

    cout << "\nDo you want to update reservations ?\n" << "YES -- 1\n" << "NO -- 2\n";
    int change;
    cin >> change;
    system("cls");
    
    if(change == 2) {
        return;
    }

    size_t updateLeft, updateRight;
    long long updatedValue;
    cout << "Enter [leftIdx RightIdx updatedValue]\n";
    cin >> updateLeft >> updateRight >> updatedValue;
    system("cls");
    --updateLeft;
    --updateRight;

    updateTree(1, 0, maxExponential - 1, updateLeft, updateRight, updatedValue);
}

long long returnReservations(size_t vertex, size_t nodeLeft, size_t nodeRight, size_t targetIdx) {

    if(nodeLeft == nodeRight) {

        return(tree[vertex] + seatsReservations[targetIdx]);
    }

    size_t mid = nodeLeft + (nodeRight - nodeLeft) / 2;

    if(mid < targetIdx) {

        return tree[vertex] + returnReservations(vertex * 2 + 1, mid + 1, nodeRight, targetIdx);
    }

    return tree[vertex] + returnReservations(vertex * 2, nodeLeft, mid, targetIdx);
}

void handleQueries(void) {

    cout << "Enter queries Count\n";
    cin >> queriesCount;
    system("cls");

    for(size_t queryIdx = 0; queryIdx < queriesCount; ++queryIdx) {

        size_t targetIdx;
        cout << "Enter questioned seat:\n";
        cin >> targetIdx;
        --targetIdx;
        system("cls");
        cout << "Seat's reservations :\n";
        cout << returnReservations(1, 0, maxExponential - 1, targetIdx);

        handleUpdates();
    }
}

void initializeRow(void) {

    cout << "Enter seats count:\n";
    cin >> seatsCount;
    system("cls");

    while(maxExponential < seatsCount) {

        maxExponential <<= 1;
    }

    seatsReservations.assign(maxExponential, 0);
    tree.assign(2 * maxExponential, 0);

    for(size_t seatIdx = 0; seatIdx < seatsCount; ++seatIdx) {

        cout << "Enter starting seat " << seatIdx << " reservation Count:\n";
        cin >> seatsReservations[seatIdx];
        system("cls");
    }
}

int main(void) {

    initializeRow();
    handleQueries();

    return EXIT_SUCCESS;
}