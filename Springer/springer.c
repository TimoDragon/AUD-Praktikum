#include <stdio.h>

#define SIZE 8
#define START_ZEILE 3
#define START_SPALTE 4

int dz[] = { 2, 1, -1, -2, -2, -1, 1, 2 };
int ds[] = { 1, 2, 2, 1, -1, -2, -2, -1 };
int brett[SIZE][SIZE];

size_t anzahlSchritte = 0;

int springer(const int zeile, const int spalte, const int num) {
    if (num == SIZE * SIZE) {
        return 1;
    }

    anzahlSchritte += 1;

    for (int i = 0; i < 8; i++) {
        const int neueZeile = zeile + dz[i];
        const int neueSpalte = spalte + ds[i];

        if (neueZeile >= 0 && neueZeile < SIZE && neueSpalte >= 0 && neueSpalte < SIZE && brett[neueZeile][neueSpalte] == 0) {
            brett[neueZeile][neueSpalte] = num + 1;
            if (springer(neueZeile, neueSpalte, num + 1) == 1) {
                return 1;
            }
            brett[neueZeile][neueSpalte] = 0;
        }
    }

    return 0;
}

int main(void) {
    brett[START_ZEILE][START_SPALTE] = 1;
    springer(START_ZEILE, START_SPALTE, 1);
    printf("%ld\n", anzahlSchritte);

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%3d", brett[i][j]);
        }
        printf("\n");
    }
}
