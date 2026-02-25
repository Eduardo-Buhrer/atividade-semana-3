#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// FUNÇÃO PARA IMPRIMIR O ARRAY
void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}


// FUNÇÃO PARA COPIAR UM ARRAY (garante comparação justa)
void copyArray(int original[], int copy[], int n) {
    for(int i = 0; i < n; i++) {
        copy[i] = original[i];
    }
}

// BUBBLE SORT
void bubbleSort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// SELECTION SORT
void selectionSort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for(int j = i + 1; j < n; j++) {
            if(arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

// INSERTION SORT
void insertionSort(int arr[], int n) {
    for(int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while(j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

// QUICK SORT

// Função para trocar valores
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Função partition (define o pivô)
int partition(int arr[], int low, int high) {
    int pivot = arr[high]; // Último elemento como pivô
    int i = low - 1;

    for(int j = low; j < high; j++) {
        if(arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// Função recursiva do Quick Sort
void quickSort(int arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// MERGE SORT

void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int L[n1], R[n2];

    for(i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for(j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;

    while(i < n1 && j < n2) {
        if(L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while(i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while(j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(int arr[], int left, int right) {
    if(left < right) {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

// FUNÇÃO PARA GERAR ARRAY ALEATÓRIO
void generateRandomArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}

// MAIN
int main() {
    int n;
    int opcao;
    
    printf("Digite o tamanho do array: ");
    scanf("%d", &n);

    int original[n];
    int arr[n];

    srand(time(NULL));
    generateRandomArray(original, n);

    do {
        printf("\n===== MENU =====\n");
        printf("1 - Bubble Sort\n");
        printf("2 - Selection Sort\n");
        printf("3 - Insertion Sort\n");
        printf("4 - Quick Sort\n");
        printf("5 - Merge Sort\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        copyArray(original, arr, n);

        clock_t inicio, fim;
        double tempo;

        inicio = clock();

        switch(opcao) {
            case 1:
                bubbleSort(arr, n);
                break;
            case 2:
                selectionSort(arr, n);
                break;
            case 3:
                insertionSort(arr, n);
                break;
            case 4:
                quickSort(arr, 0, n - 1);
                break;
            case 5:
                mergeSort(arr, 0, n - 1);
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }

        fim = clock();
        tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

        if(opcao != 0) {
            printf("\nArray ordenado:\n");
            printArray(arr, n);
            printf("Tempo de execucao: %f segundos\n", tempo);
        }

    } while(opcao != 0);

    return 0;
}