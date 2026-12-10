#include <iostream>


using namespace std;

int numberOfSteps = 0;

int highestDigit(int number) {

    int highestDigit = 0;
    while(number > 0) {

        if(number % 10 > highestDigit) {
            
            highestDigit = number % 10;

            if(highestDigit == 9) {
                return 9;
            }
        }

        number /= 10;
    }

    return highestDigit;
}

void countSteps(int number) {

    while(number > 0) {

        number -= highestDigit(number);
        ++numberOfSteps;
    }

    cout << numberOfSteps;
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //
    int number;
    cin >> number;
    countSteps(number);

    return EXIT_SUCCESS;
}