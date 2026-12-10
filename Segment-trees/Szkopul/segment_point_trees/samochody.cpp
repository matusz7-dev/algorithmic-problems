#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;

size_t racesCount, carsCount;
vector<size_t> tree;
vector<long long> carsVelocities;
size_t maxExponential = 1;

size_t pickFasterCar(size_t leftCar, size_t rightCar) {

    if(leftCar == 0) {
        return rightCar;
    }
    if(rightCar == 0) {
        return leftCar;
    }

    return (carsVelocities[leftCar - 1] >= carsVelocities[rightCar - 1]) ? leftCar : rightCar;
}

void upgradeCar(size_t targetIdx, long long value) {

    carsVelocities[targetIdx] += value;
    size_t vertex = targetIdx + maxExponential;
    tree[vertex] = targetIdx + 1;

    while(vertex > 1) {

        vertex >>= 1;

        tree[vertex] = pickFasterCar(tree[vertex << 1], tree[vertex << 1 | 1]);
    }
}

void handleUpgrades(void) {

    size_t upgradesCount;
    cin >> upgradesCount;
    for(size_t upgradeIdx = 0; upgradeIdx < upgradesCount; ++upgradeIdx) {

        size_t carIdx1;
        long long velocity;
        cin >> carIdx1 >> velocity;
        
        upgradeCar(carIdx1 - 1, velocity);
    }
}

size_t queryFastestCar(size_t vertex, size_t leftNode, size_t rightNode, size_t leftQuery, size_t rightQuery) {

    //Rozłączny przedzialm return 0
    if(rightNode < leftQuery || leftNode > rightQuery) {

        return 0;
    }
    //Czesciowo wspolny, resturnuje wierzcholek
    if(leftQuery <= leftNode && rightNode <= rightQuery) {

        return tree[vertex];
    }

    //Tak jakby filtracja, bazuje na poprzecnih działanaich

    size_t mid = leftNode + (rightNode - leftNode) / 2;

    size_t leftBest = queryFastestCar(vertex * 2, leftNode, mid, leftQuery, rightQuery);
    size_t rightBest = queryFastestCar(vertex * 2 + 1, mid + 1, rightNode, leftQuery, rightQuery);

    return(pickFasterCar(leftBest, rightBest));
}

void handleRaces(void) {

    for(size_t raceIdx = 0; raceIdx < racesCount; ++raceIdx) {

        handleUpgrades();
        size_t leftCar1, rightCar1;
        cin >> leftCar1 >> rightCar1;
        cout << queryFastestCar(1, 0, maxExponential - 1, leftCar1 - 1, rightCar1 - 1) << '\n';
    }
}

void initalizeTree(void) {

    cin >> carsCount >> racesCount;

    while(maxExponential < carsCount) {

        maxExponential <<= 1;
    }

    carsVelocities.assign(maxExponential, 0);
    tree.assign(2 * maxExponential, 0);

    for(size_t carIdx = 0; carIdx < carsCount; ++carIdx) {

        cin >> carsVelocities[carIdx];
        tree[maxExponential + carIdx] = carIdx + 1;
    }
    for(size_t vertex = maxExponential; vertex-- > 1;) {

        tree[vertex] = pickFasterCar(tree[2 * vertex], tree[2 * vertex + 1]);
    }
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initalizeTree();
    handleRaces();

    return EXIT_SUCCESS;
}