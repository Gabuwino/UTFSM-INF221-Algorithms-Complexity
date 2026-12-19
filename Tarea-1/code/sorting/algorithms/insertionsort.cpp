#include <vector>

// Fuente adaptada de: https://www.geeksforgeeks.org/insertion-sort/
// Construye el arreglo ordenado insertando cada elemento en la posición correcta, uno por uno.

void insertionSort(std::vector<int>& arr) {
    int n = arr.size();
    for(int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while(j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
