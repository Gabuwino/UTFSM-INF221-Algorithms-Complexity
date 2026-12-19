#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <map>
#include <string>
#include "algorithms/naive.cpp"
#include "algorithms/strassen.cpp"

using namespace std;
using namespace chrono;

vector<vector<int>> generateRandomMatrix(int n) {
    vector<vector<int>> mat(n, vector<int>(n));
    for(int i = 0; i < n; ++i)
        for(int j = 0; j < n; ++j)
            mat[i][j] = static_cast<double>(rand()) / RAND_MAX;
    return mat;
}

int measureMatrix(vector<vector<int>> (*func)(const vector<vector<int>>&, const vector<vector<int>>&),
                  vector<vector<int>> A, vector<vector<int>> B) {
    auto start = high_resolution_clock::now();
    vector<vector<int>> C = func(A, B);
    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}

int main() {
    srand(time(nullptr));

    vector<int> sizes = {64, 128, 256, 512}; // Casos de prueba
    map<string, vector<int>> results;
    map<string, size_t> memories;

    for(int n : sizes) {
        vector<vector<int>> A = generateRandomMatrix(n);
        vector<vector<int>> B = generateRandomMatrix(n);

        auto naiveWrapper = [](const vector<vector<int>>& A, const vector<vector<int>>& B) {
            vector<vector<int>> C;
            naiveMultiply(A, B, C);
            return C;
        };

        results["Naive"].push_back(measureMatrix(naiveWrapper, A, B));
        results["Strassen"].push_back(measureMatrix(strassen, A, B));

        // Memoria aproximada (solo al final)
        memories["Naive"] = n * n * sizeof(int);
        memories["Strassen"] = n * n * sizeof(int);
    }

    // Guardar CSV
    ofstream outFile("results.csv");
    outFile << "algorithm";
    for(int n : sizes) outFile << ",t" << n;
    outFile << ",memory\n";

    for(auto &entry : results) {
        outFile << entry.first;
        for(int t : entry.second) outFile << "," << t << "us";
        outFile << "," << memories[entry.first] << "B\n";
    }

    cout << "Mediciones de matrix multiplication completadas." << endl;
    outFile.close();
    return 0;
}
