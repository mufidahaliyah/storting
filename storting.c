#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// ===== Bubble Sort =====
void bubble_sort(float arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                float temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// ===== Selection Sort =====
void selection_sort(float arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min]) {
                min = j;
            }
        }
        float temp = arr[i];
        arr[i] = arr[min];
        arr[min] = temp;
    }
}

// ===== Insertion Sort =====
void insertion_sort(float arr[], int n) {
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    // daftar ukuran array
    int sizes[] = {1000, 5000, 10000, 20000, 50000};
    int jumlah = sizeof(sizes) / sizeof(sizes[0]);

    srand(time(NULL));

    FILE *fp = fopen("hasil_sorting.csv", "w");
    if (fp == NULL) {
        printf("Gagal membuka file!\n");
        return 1;
    }

    // header CSV
    fprintf(fp, "n,bubble,selection,insertion\n");

    for (int k = 0; k < jumlah; k++) {
        int n = sizes[k];

        float *original = (float*)malloc(n * sizeof(float));
        float *temp = (float*)malloc(n * sizeof(float));

        if (original == NULL || temp == NULL) {
            printf("Gagal alokasi memori!\n");
            return 1;
        }

        // isi array random
        for (int i = 0; i < n; i++) {
            original[i] = ((float)rand() / RAND_MAX) * 100.0;
        }

        clock_t start, end;
        double t_bubble, t_selection, t_insertion;

        // ===== Bubble Sort =====
        memcpy(temp, original, n * sizeof(float));
        start = clock();
        bubble_sort(temp, n);
        end = clock();
        t_bubble = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

        // ===== Selection Sort =====
        memcpy(temp, original, n * sizeof(float));
        start = clock();
        selection_sort(temp, n);
        end = clock();
        t_selection = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

        // ===== Insertion Sort =====
        memcpy(temp, original, n * sizeof(float));
        start = clock();
        insertion_sort(temp, n);
        end = clock();
        t_insertion = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

        // output ke terminal
        printf("\n=== n = %d ===\n", n);
        printf("Bubble   : %.3f ms\n", t_bubble);
        printf("Selection: %.3f ms\n", t_selection);
        printf("Insertion: %.3f ms\n", t_insertion);

        // simpan ke CSV
        fprintf(fp, "%d,%.6f,%.6f,%.6f\n", n, t_bubble, t_selection, t_insertion);

        free(original);
        free(temp);
    }

    fclose(fp);

    printf("\nData berhasil disimpan ke hasil_sorting.csv\n");

    return 0;
}