#include <iostream>
using namespace std;

class ArraySizeException {
    const char* message;
public:
    ArraySizeException(const char* msg) : message(msg) {}
    const char* what() const { return message; }
};

class ArrayDataException {
    int row;
    int col;
    const char* message;
public:
    ArrayDataException(int r, int c, const char* msg)
        : row(r), col(c), message(msg) {
    }
    int getRow() const { return row; }
    int getCol() const { return col; }
    const char* what() const { return message; }
};


class ArrayValueCalculator {
public:
    static int doCalc(char array[4][4][20]) {

        int sum = 0;

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {

                if (strlen(array[i][j]) == 0) {
                    throw ArrayDataException(i, j, "Empty cell");
                }

                char* endptr;
                int value = strtol(array[i][j], &endptr, 10);

                if (*endptr != '\0') {  
                    throw ArrayDataException(i, j, array[i][j]);
                }

                sum += value;
            }
        }

        return sum;
    }
};


int main() {

    char data[4][4][20] = {
        {"1", "2", "3", "4"},
        {"5", "6", "7", "8"},
        {"9", "10", "11", "12"},
        {"13", "14", "15", "X"}  
    };

    try {
        int result = ArrayValueCalculator::doCalc(data);
        cout << "Calculation result: " << result << endl;
    }
    catch (ArraySizeException& e) {
        cout << "Array size error: " << e.what() << endl;
    }
    catch (ArrayDataException& e) {
        cout << "Array data error at cell ["
            << e.getRow() << "]["
            << e.getCol() << "]" << endl;
        cout << "Details: Invalid value \"" << e.what() << "\"" << endl;
    }

    return 0;
}
