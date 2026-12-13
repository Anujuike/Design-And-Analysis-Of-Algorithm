#include <iostream>
#include <vector>

using namespace std;
using Matrix = vector<vector<long long>>;

const int Threshold = 64;

Matrix add(const Matrix& A, const Matrix& B){
    int n = A.size();
    Matrix C(n, vector<long long>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

Matrix subtract(const Matrix& A, const Matrix& B){
    int n = A.size();
    Matrix C(n, vector<long long>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] - B[i][j];
    return C;
}

Matrix standardMultiply(const Matrix& A, const Matrix& B){
    int n = A.size();
    Matrix C(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k)
            for (int j = 0; j < n; ++j)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

Matrix strassenRecursive(const Matrix& A, const Matrix& B){
    int n = A.size();
    if (n <= Threshold) {
        return standardMultiply(A, B);
    }

    int k = n / 2;
    Matrix A11(k, vector<long long>(k)), A12(k, vector<long long>(k)),
           A21(k, vector<long long>(k)), A22(k, vector<long long>(k));
    Matrix B11(k, vector<long long>(k)), B12(k, vector<long long>(k)),
           B21(k, vector<long long>(k)), B22(k, vector<long long>(k));

    // Split matrices into quadrants
    for (int i = 0; i < k; ++i){
        for (int j = 0; j < k; ++j){
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }

    // 7 recursive products
    Matrix P1 = strassenRecursive(A11, subtract(B12, B22));
    Matrix P2 = strassenRecursive(add(A11, A12), B22);
    Matrix P3 = strassenRecursive(add(A21, A22), B11);
    Matrix P4 = strassenRecursive(A22, subtract(B21, B11));
    Matrix P5 = strassenRecursive(add(A11, A22), add(B11, B22));
    Matrix P6 = strassenRecursive(subtract(A12, A22), add(B21, B22));
    Matrix P7 = strassenRecursive(subtract(A11, A21), add(B11, B12));

    // Combine into result quadrants
    Matrix C11 = add(subtract(add(P5, P4), P2), P6);
    Matrix C12 = add(P1, P2);
    Matrix C21 = add(P3, P4);
    Matrix C22 = subtract(subtract(add(P5, P1), P3), P7);

    Matrix C(n, vector<long long>(n));
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < k; ++j) {
            C[i][j]         = C11[i][j];
            C[i][j + k]     = C12[i][j];
            C[i + k][j]     = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }
    return C;
}

Matrix strassen(const Matrix& A, const Matrix& B){
    int n = A.size();
    int m = 1;
    while (m < n) m <<= 1; // Next power of 2

    // Pad matrices with zeros
    Matrix Apad(m, vector<long long>(m, 0));
    Matrix Bpad(m, vector<long long>(m, 0));
    for (int i = 0; i < n; ++i){
        for (int j = 0; j < n; ++j){
            Apad[i][j] = A[i][j];
            Bpad[i][j] = B[i][j];
        }
    }

    Matrix Cpad = strassenRecursive(Apad, Bpad);

    // converting to original matrix
    Matrix C(n, vector<long long>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = Cpad[i][j];

    return C;
}

int main(){
    Matrix A = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    Matrix B ={
        {9, 8, 7},
        {6, 5, 4},
        {3, 2, 1}
    };

    Matrix C = strassen(A, B);

    for (const auto& row : C){
        for (long long val : row) cout << val << " ";
        cout << "\n";
    }
    return 0;
}
