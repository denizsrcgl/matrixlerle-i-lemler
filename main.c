#include <stdio.h>
#define MAX 10

// Fonksiyon prototipleri
void readMatrix(int A[][MAX], int r, int c);
void printMatrix(int A[][MAX], int r, int c);
void transposeMatrix(int A[][MAX], int r, int c);
void addMatrix(int A[][MAX], int B[][MAX], int C[][MAX], int r, int c);
void multiplyMatrix(int A[][MAX], int B[][MAX], int C[][MAX], int r1, int c1, int c2);
void rowColumnSum(int A[][MAX], int r, int c);
void searchElement(int A[][MAX], int r, int c, int x);

int main() {
    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];
    int r, c, choice, x;
    int isMatrixLoaded = 0; // Matrisin okunup okunmadigini kontrol eder

    printf("Satir ve sutun sayisini gir: ");
    scanf("%d %d", &r, &c);

    do {
        // Menü
        printf("\n--- MATRIS ISLEMLERI MENU ---\n");
        printf("1. Matris Oku\n");
        printf("2. Matris Yazdir\n");
        printf("3. Transpose \n");
        printf("4. Matris Toplama\n");
        printf("5. Matris Carpma\n");
        printf("6. Satir ve Sutun Toplamlari\n");
        printf("7. Eleman Ara\n");
        printf("0. Cikis\n");
        printf("Secim yapiniz: ");
        scanf("%d", &choice);

        // Matris girilmeden islem yapilmasini engeller
        if(choice != 1 && choice != 0 && !isMatrixLoaded) {
            printf("Once matrisi girmeniz gerekiyor!\n");
            continue;
        }

        switch(choice) {

            case 1:
                printf("A matrisi elemanlarini giriniz:\n");
                readMatrix(A, r, c);
                isMatrixLoaded = 1;
                break;

            case 2:
                printMatrix(A, r, c);
                break;

            case 3:
                transposeMatrix(A, r, c);
                break;

            case 4:
                printf("B matrisi elemanlarini giriniz:\n");
                readMatrix(B, r, c);
                addMatrix(A, B, C, r, c);
                printf("Toplam matris:\n");
                printMatrix(C, r, c);
                break;

            case 5: {
                int r2, c2;

                printf("B matrisi boyutlarini gir (satir sutun): ");
                scanf("%d %d", &r2, &c2);

                // Matris çarpimi için boyut kontrolü yapar
                if(c != r2) {
                    printf("Matris boyutlari uyumsuz! Carpim yapilamaz.\n");
                    break;
                }

                printf("B matrisi elemanlarini giriniz:\n");
                readMatrix(B, r2, c2);

                multiplyMatrix(A, B, C, r, c, c2);

                printf("Carpim sonucu:\n");
                printMatrix(C, r, c2);
                break;
            }

            case 6:
                rowColumnSum(A, r, c);
                break;

            case 7:
                printf("Aranacak elemani giriniz: ");
                scanf("%d", &x);
                searchElement(A, r, c, x);
                break;

            case 0:
                printf("Program sonlandiriliyor...\n");
                break;

            default:
                printf("Gecersiz secim!\n");
        }

    } while(choice != 0);

    return 0;
}

/* ================= FONKSIYONLAR ================= */

// Matris okuma fonksiyonu
void readMatrix(int A[][MAX], int r, int c) {
    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            scanf("%d", &A[i][j]);
        }
    }
}

// Matris yazdirma fonksiyonu
void printMatrix(int A[][MAX], int r, int c) {
    printf("Matris:\n");
    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            printf("%d ", A[i][j]);
        }
        printf("\n");
    }
}

// Transpose (devrik matris)
void transposeMatrix(int A[][MAX], int r, int c) {
    printf("Transpose Matris:\n");
    for(int i = 0; i < c; i++) {
        for(int j = 0; j < r; j++) {
            printf("%d ", A[j][i]);
        }
        printf("\n");
    }
}

// Matris toplama
void addMatrix(int A[][MAX], int B[][MAX], int C[][MAX], int r, int c) {
    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

// Matris çarpma
void multiplyMatrix(int A[][MAX], int B[][MAX], int C[][MAX], int r1, int c1, int c2) {
    for(int i = 0; i < r1; i++) {
        for(int j = 0; j < c2; j++) {
            C[i][j] = 0;
            for(int k = 0; k < c1; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Satir ve sütun toplamlari
void rowColumnSum(int A[][MAX], int r, int c) {

    // Satir toplamlari
    printf("Satir toplamlari:\n");
    for(int i = 0; i < r; i++) {
        int sum = 0;
        for(int j = 0; j < c; j++) {
            sum += A[i][j];
        }
        printf("Satir %d: %d\n", i, sum);
    }

    // Sütun toplamlari
    printf("Sutun toplamlari:\n");
    for(int j = 0; j < c; j++) {
        int sum = 0;
        for(int i = 0; i < r; i++) {
            sum += A[i][j];
        }
        printf("Sutun %d: %d\n", j, sum);
    }
}

// Eleman arama
void searchElement(int A[][MAX], int r, int c, int x) {
    int found = 0;

    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            if(A[i][j] == x) {
                printf("Eleman bulundu: (%d, %d)\n", i, j);
                found = 1;
            }
        }
    }

    if(!found) {
        printf("Eleman bulunamadi.\n");
    }
}
