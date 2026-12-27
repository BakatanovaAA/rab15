// Вариант 2. В двумерном массиве хранится информация о количестве учеников в каждом
// классе каждой параллели школы с первой по одиннадцатую (в первой строке - информация
// о классах первой параллели, во второй - второй параллели и т. д.). В каждой параллели
// школы имеются четыре класса. Определить общее число учеников в параллели 5-х классов.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define PAR 11
#define KL 4

int func_rand(int a[][KL]);
int sum_parallel(int a[][KL], int k);

int main()
{
    setlocale(LC_ALL, "Rus");
    srand((unsigned)time(NULL));
    int a[PAR][KL], i, j, sum;

    func_rand(a);
    printf("Параллель   А   Б   В   Г\n");
    for (i = 0; i < PAR; i++)
    {
        printf("%9d", i + 1);
        for (j = 0; j < KL; j++)
            printf("%4d", a[i][j]);
        printf("\n");
    }

    sum = sum_parallel(a, 5);
    printf("Всего учеников в 5-х классах: %d\n", sum);

    return 0;
}

int func_rand(int a[][KL])
{
    int i, j;
    for (i = 0; i < PAR; i++)
        for (j = 0; j < KL; j++)
            a[i][j] = rand() % 16 + 15;
    return PAR * KL;
}

int sum_parallel(int a[][KL], int k)
{
    int j, sum = 0;
    for (j = 0; j < KL; j++)
        sum += a[k - 1][j];
    return sum;
}
