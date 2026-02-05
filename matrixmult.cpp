#include <iostream>
#include <iomanip>
#include <algorithm>
#include <string>
using namespace std;

int *getArrayData(string prompt, int size) {
    // returns a single row of an array, provides a prompt for user input to the array
    int *array = new int[size];
    cout << prompt << endl;
    for (int i = 0; i < size; i++) {
        cin >> array[i];
    }
    return array;
}

int det2x2Array(int** array) {
    // Formula for determinant of 2x2 array: (top-left * bottom-right) - (bottom-left * top-right)
    int det;
    det = (array[0][0] * array[1][1]) - (array[0][1] * array[1][0]);
    return det;
}

int det3x3Array(int** array) {
    int det, det_subA, det_subB, det_subC;
    
    // array contains a 3x3 matrix, with elements from a_1 to c_3
    // submatrix allocation and assignment, dynamic allocation in main guarantees valid access (assuming just integer input)
    int **subMatrix = new int*[2];
    for (int i = 0; i < 2; i++) {
        subMatrix[i] = new int[2];
    }
    subMatrix[0][0] = array[1][1], subMatrix[0][1] = array[1][2];
    subMatrix[1][0] = array[2][1], subMatrix[1][1] = array[2][2];

    // Method of minors: 
    // a_1 (array[0][0]) * determinant of subarray from array[1][1] to array[2][2]
    det_subA = (array[0][0]) * det2x2Array(subMatrix);

    // Reassignment of first column of subarray for next step
    subMatrix[0][0] = array[1][0], subMatrix[1][0] = array[2][0];

    // b_1 (array[0][1]) * determinant of subarray, first column replaced by array[1][0] & array[2][0] (first column, last two rows), + reassignment
    det_subB = (array[0][1]) * det2x2Array(subMatrix);
    subMatrix[0][1] = array[1][1], subMatrix[1][1] = array[2][1];

    // c_1 (array[0][2]) * determinant of subarray, second column replaced by array[1][2] & array[2][2] (second column of first subarray)
    det_subC = (array[0][2]) * det2x2Array(subMatrix);

    // Method of minors: determinant of array = detA - detB + detC
    det = det_subA - det_subB + det_subC;

    delete[] subMatrix[1];
    delete[] subMatrix[0];
    delete[] subMatrix;

    return det;
}

int main() {
    int size, i;

    cout << "Enter size of matrix to solve: " << endl;
    cin >> size;
    if (size < 2 || size > 3) {
        throw out_of_range("invalid size of array");
    }

    int **matrix = new int*[size];
    if (size == 2) {
        int *c2;
        int tmp[size];
        matrix[0] = getArrayData("Enter first row of coefficients: ", size);
        matrix[1] = getArrayData("Enter second row of coefficients: ", size);
        c2 = getArrayData("Enter constants (right of equal sign): ", size);

        int det = det2x2Array(matrix);
        if (det == 0) {
            cout << "Zero determinant: zero or infinite solutions" << endl;
            return 0;
        }

        // determinant of matrix, w/ x-vals replaced by constants
        tmp[0] = matrix[0][0], tmp[1] = matrix[1][0];
        matrix[0][0] = c2[0], matrix[1][0] = c2[1];
        int detX = det2x2Array(matrix);

        // determinant of matrix, w/ y-vals replaced by constants
        matrix[0][0] = tmp[0], matrix[1][0] = tmp[1];
        matrix[0][1] = c2[0], matrix[1][1] = c2[1];
        int detY = det2x2Array(matrix);

        // solutions by Cramer's Rule: det. or var-replaced matrix divided by determinant of original matrix
        double solX = detX / static_cast<double>(det);
        double solY = detY / static_cast<double>(det);

        cout << "Solution to the system of equations: (" << solX << ", " << solY << ")" << endl;
        delete[] matrix[1];
        delete[] matrix[0];
        delete[] matrix;
        delete[] c2;
    }

    if (size == 3) {
        int *c3 = new int[size];
        int tmp[size];
        matrix[0] = getArrayData("Enter first row of coefficients: ", size);
        matrix[1] = getArrayData("Enter second row coefficients: ", size);
        matrix[2] = getArrayData("Enter third row coefficients: ", size);
        c3 = getArrayData("Enter constants (right of equal sign): ", size);

        int det = det3x3Array(matrix);
        cout << det << endl;
        if (det == 0) {
            cout << "Zero determinant: zero or infinite solutions" << endl;
            return 0;
        }

        // determinant of matrix, w/ x-vals replaced by constants
        for (i = 0; i < size; i++) {
            tmp[i] = matrix[0][i];
            matrix[0][i] = c3[i];
        }
        int detX = det3x3Array(matrix);

        // determinant of matrix, w/ y-vals replaced by constants
        for (i = 0; i < size; i++) {
            matrix[0][i] = tmp[i];
            tmp[i] = matrix[1][i];
            matrix[1][i] = c3[i];
        }
        int detY = det3x3Array(matrix);

        // determinant of matrix, w/ z-vals replaced by constants
        for (i = 0; i < size; i++) {
            matrix[1][i] = tmp[i];
            matrix[2][i] = c3[i];
        }
        int detZ = det3x3Array(matrix);

        double solX = detX / static_cast<double>(det);
        double solY = detY / static_cast<double>(det);
        double solZ = detZ / static_cast<double>(det);

        cout << "Solution to the system of equations: (" << solX << ", " << solY  << ", " << solZ << ")" << endl;
        for (i = size; i >= 0; i--) {
            delete[] matrix[i];
        }
        delete[] matrix;
        delete[] c3;
    }

    return 0;
}