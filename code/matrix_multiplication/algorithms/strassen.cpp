#include <iostream>
#include <vector>

//  Fuente adaptada de: https://www.geeksforgeeks.org/dsa/strassens-matrix-multiplication-algorithm-implementation/

using namespace std;

typedef vector<vector<int>> Matrix;

// suma de matrices
Matrix suma(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C(n, vector<int>(n));
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

// resta de matrices
Matrix resta(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C(n, vector<int>(n));
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            C[i][j] = A[i][j] - B[i][j];
    return C;
}

// multiplicación naive
Matrix multiplicacion_basica(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C(n, vector<int>(n, 0));
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            for(int k=0;k<n;k++)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

// dividir matriz en 4 submatrices
void dividir(const Matrix& A, Matrix& A11, Matrix& A12, Matrix& A21, Matrix& A22) {
    int n = A.size()/2;
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++){
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j+n];
            A21[i][j] = A[i+n][j];
            A22[i][j] = A[i+n][j+n];
        }
}

// combinar 4 submatrices
Matrix combinar(const Matrix& A11, const Matrix& A12, const Matrix& A21, const Matrix& A22) {
    int n = A11.size();
    Matrix C(2*n, vector<int>(2*n));
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++){
            C[i][j] = A11[i][j];
            C[i][j+n] = A12[i][j];
            C[i+n][j] = A21[i][j];
            C[i+n][j+n] = A22[i][j];
        }
    return C;
}

// Strassen optimizado
Matrix strassen(const Matrix& A, const Matrix& B) {
    int n = A.size();
    if(n <= 64) // cutoff a naive
        return multiplicacion_basica(A,B);

    int k = n/2;
    Matrix A11(k, vector<int>(k)), A12(k, vector<int>(k)), A21(k, vector<int>(k)), A22(k, vector<int>(k));
    Matrix B11(k, vector<int>(k)), B12(k, vector<int>(k)), B21(k, vector<int>(k)), B22(k, vector<int>(k));

    dividir(A,A11,A12,A21,A22);
    dividir(B,B11,B12,B21,B22);

    // matrices temporales para M1..M7
    Matrix T1(k, vector<int>(k)), T2(k, vector<int>(k));

    Matrix M1 = strassen(suma(A11,A22), suma(B11,B22));
    Matrix M2 = strassen(suma(A21,A22), B11);
    Matrix M3 = strassen(A11, resta(B12,B22));
    Matrix M4 = strassen(A22, resta(B21,B11));
    Matrix M5 = strassen(suma(A11,A12), B22);
    Matrix M6 = strassen(resta(A21,A11), suma(B11,B12));
    Matrix M7 = strassen(resta(A12,A22), suma(B21,B22));

    return combinar(
        suma(resta(suma(M1,M4),M5),M7),
        suma(M3,M5),
        suma(M2,M4),
        suma(resta(suma(M1,M3),M2),M6)
    );
}
