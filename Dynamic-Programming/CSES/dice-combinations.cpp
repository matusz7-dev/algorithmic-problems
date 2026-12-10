#include <iostream>
#include <vector>

using namespace std;


class PermutationsWays {

    private:
        const long long modulo = 1e9 + 7;
        int number;
        vector<long long> possibleWays;
    public:

        PermutationsWays(int n) :
            number(n), possibleWays(n + 1, 0LL) {
                possibleWays[0] = 1LL;
            }
        

        void countWays() {

            long long sumLast6Elements = 0;
            
            for(size_t curNumber = 1; curNumber < number + 1; ++curNumber) {

                if(curNumber > 5) {
                    sumLast6Elements = possibleWays[curNumber - 1] % modulo + possibleWays[curNumber - 2] % modulo + possibleWays[curNumber - 3] % modulo 
                        + possibleWays[curNumber - 4] % modulo + possibleWays[curNumber - 5] % modulo + possibleWays[curNumber - 6] % modulo;
                }
                else {
                    sumLast6Elements += possibleWays[curNumber - 1];
                }

                possibleWays[curNumber] = sumLast6Elements % modulo;

            }
            cout << possibleWays[number];
        }


};

int main(void) {
    int n;
    cin >> n;
    PermutationsWays DiceThrows(n);
    DiceThrows.countWays();

    return EXIT_SUCCESS;
}