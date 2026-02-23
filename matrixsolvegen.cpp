#include <iostream>
#include <cmath>
#include <cstdlib>
#include <vector>
using namespace std;

double *getMatrixValues(int r, int sizeC) {
    double *row = new double[sizeC];
    cout << "Enter data of row " << (r + 1) << " (space-separated, integers only): " << endl;
    for (int j = 0; j < sizeC; j++) {
        cin >> row[j];
    }
    return row;
}

void intoRowEchelon(double** matrix, int sizeR, int sizeC) {
    int h = 0, k = 0;
    int i_max;
    while ((h < sizeR) && (k < sizeC)) {
        double tmp = 0;
        for (int i = 0; i < sizeR; i++) {
            if (fabs(matrix[i][k]) > fabs(tmp)) {
                tmp = matrix[i][k];
                i_max = i;
            }
            // Debug: output i_max
            // cout << i_max << endl;
        }
        if (matrix[i_max][k] == 0) {
            k++;
            continue;
        } else {
            for (int i = h + 1; i < sizeR; i++) {
                double f = (matrix[i][k])/(matrix[h][k]);
                matrix[i][k] = 0;
                for (int j = k + 1; j < sizeC; j++) {
                    matrix[i][j] = matrix[i][j] - (matrix[h][j] * f);
                }
            }
        }
        h++;
        k++;
    }
}

vector<double> solveRowEchelon (double** matrix, int sizeR, int sizeC) {
    vector<double> sols(sizeR, 0);
        for (int i = sizeR - 1; i >= 0; --i) {
            double sum = 0.0;
            int pivotCol = -1;
            // find pivot column for current row
            for (int find = 0; find < sizeC; ++find) {
                if (abs(matrix[i][find]) > 1e-9) {
                    pivotCol = find;
                    break;
                }
            }
            if (pivotCol == -1) {
                // Case 1: No solution/inconsistent system
                if (abs(matrix[i][sizeC - 1]) > 1e-9) {
                    cout << "No unique solution" << endl;
                    vector<double> empty;
                    return empty;
                }
                continue;
            }
            for (int j = pivotCol + 1; j < sizeC - 1; ++j) {
                sum += matrix[i][j] * sols[j];
            }
            sols[pivotCol] = (matrix[i][sizeC - 1] - sum) / matrix[i][pivotCol];
        }
        return sols;
}

int main(int argc, char**argv) {
    int sizeR, sizeC;
    if (argc != 3) {
        cout << "Usage: ./matrixsolvegen matrix_rows matrix_cols" << endl;
        return -1;
    } else {
        sizeR = atoi(argv[1]);
        sizeC = atoi(argv[2]);
    }

    double **matrix = new double*[sizeR];
    for (int r = 0; r < sizeR; r++) {
        matrix[r] = getMatrixValues(r, sizeC);
    }
    intoRowEchelon(matrix, sizeR, sizeC);
    
    /* Debug: outputs matrix in (hopefully) row-echelon form
    cout << "Row-Echelon form matrix: " << endl;
    for (int i = 0; i < sizeR; i++) {
        for (int j = 0; j < sizeC; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    */

    vector<double> sols = solveRowEchelon(matrix, sizeR, sizeC);
    cout << "Solutions: " << endl;
    for (int i = 0; i < sizeR; i++) {
        cout << "x_" << (i + 1) << " = " << sols.at(i) << endl;
    }

    // Freeing dynamically allocated memory
    for (int r = 0; r < sizeR; r++) {
        delete[] matrix[r];
    }
    delete[] matrix;

    return 0;

}