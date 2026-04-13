#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Fungsi Alokasi Memori Dinamis [cite: 247-258]
int** alloc_m(int n) {
    int** m = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        m[i] = (int*)malloc(n * sizeof(int));
    }
    return m;
}

// Fungsi Membebaskan Memori [cite: 48-49]
void free_m(int** m, int n) {
    for (int i = 0; i < n; i++) free(m[i]);
    free(m);
}

// Inisialisasi Matriks dengan Nilai Random [cite: 261-269]
void init_rand(int** m, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            m[i][j] = rand() % 10;
}

// Operasi Penjumlahan dan Pengurangan Matriks untuk Strassen
void add(int** A, int** B, int** C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) C[i][j] = A[i][j] + B[i][j];
}

void sub(int** A, int** B, int** C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) C[i][j] = A[i][j] - B[i][j];
}

// Modul 1: Perkalian Matriks Standar O(n^3) [cite: 27-45]
void multiply_standard(int** A, int** B, int** C, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = 0;
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Modul 2: Perkalian Strassen Rekursif [cite: 54-75]
void strassen(int** A, int** B, int** C, int n) {
    if (n <= 64) { // Base case: Gunakan standar jika ukuran kecil untuk efisiensi
        multiply_standard(A, B, C, n);
        return;
    }

    int new_n = n / 2;
    int** a00 = alloc_m(new_n); int** a01 = alloc_m(new_n);
    int** a10 = alloc_m(new_n); int** a11 = alloc_m(new_n);
    int** b00 = alloc_m(new_n); int** b01 = alloc_m(new_n);
    int** b10 = alloc_m(new_n); int** b11 = alloc_m(new_n);
    int** m1 = alloc_m(new_n);  int** m2 = alloc_m(new_n);
    int** m3 = alloc_m(new_n);  int** m4 = alloc_m(new_n);
    int** m5 = alloc_m(new_n);  int** m6 = alloc_m(new_n);
    int** m7 = alloc_m(new_n);
    int** tempA = alloc_m(new_n); int** tempB = alloc_m(new_n);

    // Fase 1: Divide [cite: 56-63]
    for (int i = 0; i < new_n; i++) {
        for (int j = 0; j < new_n; j++) {
            a00[i][j] = A[i][j]; a01[i][j] = A[i][j+new_n];
            a10[i][j] = A[i+new_n][j]; a11[i][j] = A[i+new_n][j+new_n];
            b00[i][j] = B[i][j]; b01[i][j] = B[i][j+new_n];
            b10[i][j] = B[i+new_n][j]; b11[i][j] = B[i+new_n][j+new_n];
        }
    }

    // Fase 2: Rekursi (Rumus M1-M7) [cite: 80-85]
    add(a00, a11, tempA, new_n); add(b00, b11, tempB, new_n);
    strassen(tempA, tempB, m1, new_n); // M1

    add(a10, a11, tempA, new_n);
    strassen(tempA, b00, m2, new_n); // M2

    sub(b01, b11, tempB, new_n);
    strassen(a00, tempB, m3, new_n); // M3

    sub(b10, b00, tempB, new_n);
    strassen(a11, tempB, m4, new_n); // M4

    add(a00, a01, tempA, new_n);
    strassen(tempA, b11, m5, new_n); // M5

    sub(a10, a00, tempA, new_n); add(b00, b01, tempB, new_n);
    strassen(tempA, tempB, m6, new_n); // M6

    sub(a01, a11, tempA, new_n); add(b10, b11, tempB, new_n);
    strassen(tempA, tempB, m7, new_n); // M7

    // Fase 3: Conquer [cite: 91-97]
    for (int i = 0; i < new_n; i++) {
        for (int j = 0; j < new_n; j++) {
            C[i][j] = m1[i][j] + m4[i][j] - m5[i][j] + m7[i][j];
            C[i][j+new_n] = m3[i][j] + m5[i][j];
            C[i+new_n][j] = m2[i][j] + m4[i][j];
            C[i+new_n][j+new_n] = m1[i][j] - m2[i][j] + m3[i][j] + m6[i][j];
        }
    }

    // Bebaskan Memori Sementara
    free_m(a00, new_n); free_m(a01, new_n); free_m(a10, new_n); free_m(a11, new_n);
    free_m(b00, new_n); free_m(b01, new_n); free_m(b10, new_n); free_m(b11, new_n);
    free_m(m1, new_n); free_m(m2, new_n); free_m(m3, new_n); free_m(m4, new_n);
    free_m(m5, new_n); free_m(m6, new_n); free_m(m7, new_n);
    free_m(tempA, new_n); free_m(tempB, new_n);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Penggunaan: %s <ukuran_N>\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[1]);
    srand(time(NULL));

    int** A = alloc_m(n);
    int** B = alloc_m(n);
    int** C_std = alloc_m(n);
    int** C_str = alloc_m(n);

    init_rand(A, n);
    init_rand(B, n);

    printf("--- Analisis Matriks N = %d ---\n", n);

    // Ukur Waktu Standar
    clock_t start = clock();
    multiply_standard(A, B, C_std, n);
    clock_t end = clock();
    printf("Waktu Standar : %f detik\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Ukur Waktu Strassen
    start = clock();
    strassen(A, B, C_str, n);
    end = clock();
    printf("Waktu Strassen: %f detik\n", (double)(end - start) / CLOCKS_PER_SEC);

    free_m(A, n); free_m(B, n); free_m(C_std, n); free_m(C_str, n);
    return 0;
}