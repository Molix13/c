#include <stdio.h>

#define N 10
#define MIN_VALUE (-32768)
#define MAX_VALUE 32767

typedef struct {
    int re; 
    int im; 
} Complex;

int main(void) {
    Complex s[N];
    long long energy = 0;

    for (int i = 0; i < N; i++) {
        printf("Введите re и im для s[%d] (от %d до %d): ",
               i, MIN_VALUE, MAX_VALUE);

        if (scanf("%d %d", &s[i].re, &s[i].im) != 2) {
            printf("Ошибка ввода.\n");
            return 1;
        }

        if (s[i].re < MIN_VALUE || s[i].re > MAX_VALUE ||
            s[i].im < MIN_VALUE || s[i].im > MAX_VALUE) {
            printf("Значения должны быть в диапазоне от %d до %d.\n",
                   MIN_VALUE, MAX_VALUE);
            return 1;
        }
    }

    for (int i = 0; i < N; i++) {
        printf("s[%d] = %.1f + j(%.1f)\n",
               i, (double)s[i].re, (double)s[i].im);

        energy += (long long)s[i].re * s[i].re
                + (long long)s[i].im * s[i].im;
    }

    printf("Энергия сигнала: %lld\n", energy);

    int maxIndex = 0;
    for (int i = 1; i < N; i++) {
        if (s[i].re > s[maxIndex].re) {
            maxIndex = i;
        }
    }

    printf("Максимальная действительная часть: %d, индекс: %d\n",
           s[maxIndex].re, maxIndex);

    return 0;
}