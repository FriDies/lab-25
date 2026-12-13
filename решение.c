#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

#define MAXN 100
#define N3 1000
#define K3 10
#define R3 40

int arr[MAXN];
double darr[MAXN];
int bigarr[N3];

int rand10(int mmax);
double randdbl(double dmin, double dmax);
int* randarr(int* arr, int n, int mmax);
double* randdarr(double* arr, int n, double dm);
int gisto(int* arr, int n, int* cnt, int k);
int* revers_k(int* arr, int n, int k);

int main()
{
    int choice, i, j, m, k, mmax, n, nmax, stars;
    double dmin, dmax, dm;
    int* counter;

    system("chcp 1251 > nul");
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    counter = (int*)malloc(K3 * sizeof(int));
    if (counter == NULL) return 0;

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА 25 =====\n");
        printf("1 - Задание 1 (Угадай число)\n");
        printf("2 - Задание 2 (Генерация чисел и массивов)\n");
        printf("3 - Задание 3 (Гистограмма)\n");
        printf("4 - ДЗ (Вариант 21: Реверс каждых K элементов)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            m = 1 + rand() % 10;
            printf("\nЗагадано число от 1 до 10. Введите ваш вариант: ");
            scanf("%d", &k);

            if (k == m)
                printf("Поздравляю! Вы угадали число %d.\n", m);
            else
                printf("Не угадали. Было загадано число %d.\n", m);
            break;

        case 2:
            printf("\nВведите верхнюю границу mmax (>= 1): ");
            scanf("%d", &mmax);
            if (mmax < 1) { printf("Ошибка: mmax >= 1\n"); break; }
            printf("Случайное целое (1..%d): %d\n", mmax, rand10(mmax));

            printf("Введите границы вещественного dmin и dmax: ");
            scanf("%lf %lf", &dmin, &dmax);
            if (dmin >= dmax) { printf("Ошибка: dmin < dmax\n"); break; }
            printf("Случайное вещественное: %.4lf\n", randdbl(dmin, dmax));

            printf("Введите размер массивов n (1..%d): ", MAXN);
            scanf("%d", &n);
            if (n < 1 || n > MAXN) { printf("Ошибка: неверный размер\n"); break; }

            randarr(arr, n, mmax);
            printf("Массив целых (1..%d): ", mmax);
            for (i = 0; i < n; i++) printf("%d ", arr[i]);
            printf("\n");

            printf("Введите границу dm (> 0) для [-dm; +dm]: ");
            scanf("%lf", &dm);
            if (dm <= 0.0) { printf("Ошибка: dm > 0\n"); break; }

            randdarr(darr, n, dm);
            printf("Массив вещественных: ");
            for (i = 0; i < n; i++) printf("%.3lf ", darr[i]);
            printf("\n");
            break;

        case 3:
            randarr(bigarr, N3, K3);
            nmax = gisto(bigarr, N3, counter, K3);

            printf("\nГистограмма частот (%d чисел от 1 до %d):\n", N3, K3);
            for (i = 0; i < K3; i++)
            {
                stars = (int)((double)counter[i] / counter[nmax] * R3);
                printf("%2d (%3d): ", i + 1, counter[i]);
                for (j = 0; j < stars; j++) putchar('*');
                putchar('\n');
            }
            break;

        case 4:
            printf("\nВведите размер массива n (1..%d): ", MAXN);
            if (scanf("%d", &n) != 1 || n < 1 || n > MAXN) { printf("Ошибка\n"); break; }

            printf("Введите верхнюю границу mmax (>= 1): ");
            if (scanf("%d", &mmax) != 1 || mmax < 1) { printf("Ошибка\n"); break; }

            printf("Введите K (размер блока): ");
            if (scanf("%d", &k) != 1 || k < 1) { printf("Ошибка\n"); break; }

            randarr(arr, n, mmax);
            printf("Исходный массив:          ");
            for (i = 0; i < n; i++) printf("%d ", arr[i]);
            printf("\n");

            revers_k(arr, n, k);
            printf("После реверса по %d эл.: ", k);
            for (i = 0; i < n; i++) printf("%d ", arr[i]);
            printf("\n");
            break;

        case 0:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: неверный пункт меню.\n");
            break;
        }
    } while (choice != 0);

    free(counter);
    return 0;
}

int rand10(int mmax)
{
    return 1 + rand() % mmax;
}

double randdbl(double dmin, double dmax)
{
    return dmin + (double)rand() / RAND_MAX * (dmax - dmin);
}

int* randarr(int* arr, int n, int mmax)
{
    int i;
    if (n > MAXN || n < 1) return arr;
    for (i = 0; i < n; i++) arr[i] = rand10(mmax);
    return arr;
}

double* randdarr(double* arr, int n, double dm)
{
    int i;
    if (n > MAXN || n < 1) return arr;
    for (i = 0; i < n; i++) arr[i] = randdbl(-dm, dm);
    return arr;
}

int gisto(int* arr, int n, int* cnt, int k)
{
    int i, nmax;
    for (i = 0; i < k; i++) cnt[i] = 0;
    for (i = 0; i < n; i++)
    {
        if (arr[i] >= 1 && arr[i] <= k) cnt[arr[i] - 1]++;
    }
    nmax = 0;
    for (i = 1; i < k; i++) if (cnt[i] > cnt[nmax]) nmax = i;
    return nmax;
}

int* revers_k(int* arr, int n, int k)
{
    int start = 0;
    while (start < n)
    {
        int end = start + k - 1;
        if (end >= n) end = n - 1;

        int left = start;
        int right = end;
        while (left < right)
        {
            int temp = arr[left];
            arr[left] = arr[right];
            arr[right] = temp;
            left++;
            right--;
        }
        start += k;
    }
    return arr;
}