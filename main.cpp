// Main348Lab 9 
// Matrix operations with file I/O

#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

using Matrix = vector<vector<int>>;

// print a matrix with aligned columns
void printMatrix(const Matrix& M, const string& title) {
    cout << title << "\n";
    if (M.empty()) {
        cout << "(empty)\n\n";
        return;
    }
    int W = 4; // column width
    for (const auto& row : M) {
        for (int x : row) cout << setw(W) << x;
        cout << "\n";
    }
    cout << "\n";
}

// read N and then two NxN matrices from a file
// file format:
// N
// (N rows for A)
// (N rows for B)
bool readTwoMatricesFromFile(const string& path, int& N, Matrix& A, Matrix& B) {
    ifstream fin(path);
    if (!fin) {
        cout << "Error: cannot open file: " << path << "\n";
        return false;
    }

    if (!(fin >> N) || N <= 0) {
        cout << "Error: invalid N in file.\n";
        return false;
    }

    A.assign(N, vector<int>(N, 0));
    B.assign(N, vector<int>(N, 0));

    // read A
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (!(fin >> A[i][j])) {
                cout << "Error: not enough numbers for Matrix A.\n";
                return false;
            }
        }
    }

    // read B
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (!(fin >> B[i][j])) {
                cout << "Error: not enough numbers for Matrix B.\n";
                return false;
            }
        }
    }

    return true;
}

// A + B
Matrix add(const Matrix& A, const Matrix& B) {
    int N = (int)A.size();
    Matrix C(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

// A * B ( triple loop)
Matrix multiply(const Matrix& A, const Matrix& B) {
    int N = (int)A.size();
    Matrix C(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++) {
        for (int k = 0; k < N; k++) {
            for (int j = 0; j < N; j++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

// print sums of main and secondary diagonals
void printDiagonalSums(const Matrix& M, const string& name) {
    int N = (int)M.size();
    int mainSum = 0;
    int secSum = 0;
    for (int i = 0; i < N; i++) {
        mainSum += M[i][i];
        secSum  += M[i][N - 1 - i];
    }
    cout << "Diagonal sums (" << name << "): main = "
         << mainSum << ", secondary = " << secSum << "\n";
}

// swap two rows if inside bounds
bool swapRows(Matrix& M, int r1, int r2) {
    int N = (int)M.size();
    if (r1 < 0 || r2 < 0 || r1 >= N || r2 >= N) return false;
    swap(M[r1], M[r2]);
    return true;
}

// swap two columns if inside bounds
bool swapCols(Matrix& M, int c1, int c2) {
    int N = (int)M.size();
    if (N == 0) return false;
    if (c1 < 0 || c2 < 0 || c1 >= N || c2 >= N) return false;
    for (int i = 0; i < N; i++) swap(M[i][c1], M[i][c2]);
    return true;
}

// update one element if inside bounds
bool updateElem(Matrix& M, int r, int c, int newVal) {
    int N = (int)M.size();
    if (r < 0 || c < 0 || r >= N || c >= N) return false;
    M[r][c] = newVal;
    return true;
}

int main(int argc, char* argv[]) {
    // 1. get file path
    string path;
    if (argc >= 2) {
        path = argv[1];
    } else {
        cout << "Enter input file path: ";
        getline(cin, path);
        if (path.empty()) getline(cin, path); // handle stray newline
    }

    int N = 0;
    Matrix A, B;

    if (!readTwoMatricesFromFile(path, N, A, B)) {
        return 1; // error already shown
    }

    cout << "Loaded N = " << N << "\n\n";
    printMatrix(A, "Matrix A:");
    printMatrix(B, "Matrix B:");

    // 2. add and print
    Matrix S = add(A, B);
    printMatrix(S, "A + B:");

    // 3. multiply and print
    Matrix P = multiply(A, B);
    printMatrix(P, "A * B:");

    // 4. diagonal sums (for both matrices)
    printDiagonalSums(A, "A");
    printDiagonalSums(B, "B");
    cout << "\n";

    // 5. swap rows in A
    cout << "Swap two rows in A (0-based). Enter r1 r2 (or -1 -1 to skip): ";
    int r1, r2;
    if (cin >> r1 >> r2) {
        if (!(r1 == -1 && r2 == -1)) {
            if (swapRows(A, r1, r2)) {
                printMatrix(A, "A after row swap:");
            } else {
                cout << "Invalid row indices. No change.\n\n";
            }
        }
    }

    // 6. swap cols in A
    cout << "Swap two columns in A (0-based). Enter c1 c2 (or -1 -1 to skip): ";
    int c1, c2;
    if (cin >> c1 >> c2) {
        if (!(c1 == -1 && c2 == -1)) {
            if (swapCols(A, c1, c2)) {
                printMatrix(A, "A after column swap:");
            } else {
                cout << "Invalid column indices. No change.\n\n";
            }
        }
    }

    // 7. update one element in A
    cout << "Update one element in A. Enter r c newVal (or -1 -1 0 to skip): ";
    int ur, uc, newVal;
    if (cin >> ur >> uc >> newVal) {
        if (!(ur == -1 && uc == -1)) {
            if (updateElem(A, ur, uc, newVal)) {
                printMatrix(A, "A after update:");
            } else {
                cout << "Invalid indices. No change.\n\n";
            }
        }
    }

    cout << "Done.\n";
    return 0;
}