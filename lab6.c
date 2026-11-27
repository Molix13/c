#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define EPS 1e-12
double determinant(const double *src, double *work, int n) {
    memcpy(work, src, (size_t)n * n * sizeof(double));

    double maxElement = 0.0;
    for (int i = 0; i < n * n; i++) {
        double value = fabs(work[i]);
        if (value > maxElement) {
            maxElement = value;
        }
    }

    if (maxElement == 0.0) {
        return 0.0;
    }

    double det = 1.0;
    int sign = 1;

    for (int col = 0; col < n; col++) {
          int pivotRow = col;
        for (int row = col + 1; row < n; row++) {
            if (fabs(work[row * n + col]) >
                fabs(work[pivotRow * n + col])) {
                pivotRow = row;
            }
        }

        double pivot = work[pivotRow * n + col];
         if (fabs(pivot) < EPS * maxElement) {
            return 0.0;
        }
        if (pivotRow != col) {
            for (int j = 0; j < n; j++) {
                double temp = work[col * n + j];
                work[col * n + j] = work[pivotRow * n + j];
                work[pivotRow * n + j] = temp;
            }
            sign = -sign;
        }

        pivot = work[col * n + col];
        det *= pivot;
        for (int row = col + 1; row < n; row++) {
            double factor = work[row * n + col] / pivot;

            for (int j = col + 1; j < n; j++) {
                work[row * n + j] -= factor * work[col * n + j];
            }

            work[row * n + col] = 0.0;
        }
    }
    return sign * det;
}

int main(void) {
    int n;

    printf("Введите размер системы N: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Некорректный размер системы.\n");
        return 1;
    }

    double *A = malloc((size_t)n * n * sizeof(double));
    double *b = malloc((size_t)n * sizeof(double));
    double *replaced = malloc((size_t)n * n * sizeof(double));
    double *work = malloc((size_t)n * n * sizeof(double));
    double *x = malloc((size_t)n * sizeof(double));

    if (A == NULL || b == NULL || replaced == NULL ||
        work == NULL || x == NULL) {
        printf("Не удалось выделить память.\n");
        free(A);
        free(b);
        free(replaced);
        free(work);
        free(x);
        return 1;
    }

    printf("Введите коэффициенты матрицы A построчно:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%lf", &A[i * n + j]) != 1) {
                printf("Ошибка ввода коэффициентов.\n");
                free(A);
                free(b);
                free(replaced);
                free(work);
                free(x);
                return 1;
            }
        }
    }

    printf("Введите %d элементов столбца свободных членов:\n", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%lf", &b[i]) != 1) {
            printf("Ошибка ввода свободных членов.\n");
            free(A);
            free(b);
            free(replaced);
            free(work);
            free(x);
            return 1;
        }
    }

    double detA = determinant(A, work, n);

    if (fabs(detA) < EPS) {
        printf("Определитель равен нулю или слишком мал.\n");
        printf("Система не имеет единственного решения.\n");
    } else {
        printf("det(A) = %.10g\n", detA);
        for (int col = 0; col < n; col++) {
            memcpy(replaced, A, (size_t)n * n * sizeof(double));
             for (int row = 0; row < n; row++) {
                replaced[row * n + col] = b[row];
            }

            double detReplaced = determinant(replaced, work, n);
            x[col] = detReplaced / detA;
        }

        printf("Решение системы:\n");
        for (int i = 0; i < n; i++) {
            printf("x[%d] = %.10g\n", i + 1, x[i]);
        }
    }

    free(A);
    free(b);
    free(replaced);
    free(work);
    free(x);

    return 0;
}