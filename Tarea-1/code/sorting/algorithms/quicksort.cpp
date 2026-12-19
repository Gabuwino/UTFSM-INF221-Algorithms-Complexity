#include <vector>
#include <cstdlib>  // rand()
#include <ctime>    // time()

// Fuente adaptada de: https://www.geeksforgeeks.org/quick-sort/
// Elige un pivote, divide el arreglo en elementos menores y mayores que el, y aplica recursión.

int partition(std::vector<int>& arr, int low, int high) {
    srand(time(nullptr));
    int pivotIndex = low + rand() % (high - low + 1);
    std::swap(arr[pivotIndex], arr[high]); // Mover el pivote al final
    int pivot = arr[high];

    int i = low - 1;
    for(int j = low; j < high; ++j) {
        if(arr[j] <= pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(std::vector<int>& arr, int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

