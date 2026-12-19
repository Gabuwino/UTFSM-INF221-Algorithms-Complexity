#include <vector>

// Fuente adaptada de: https://www.geeksforgeeks.org/cpp/cpp-matrix-multiplication/

// Multiplicación de matrices Naive
void naiveMultiply(const std::vector<std::vector<int>>& A,
                   const std::vector<std::vector<int>>& B,
                   std::vector<std::vector<int>>& C) {
    int n = A.size();
    int m = B[0].size();
    int p = B.size(); // columnas de A = filas de B

    C.assign(n, std::vector<int>(m, 0));

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            for(int k = 0; k < p; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}
