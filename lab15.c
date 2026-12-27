#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <locale.h>

#define N 9
#define M 7

double func_element(int type, int i, int j);
char* func_tekst(double x, int type, char* s);
int min_stroka(double a[][N], int m, int k);
int max_stolb(double a[][N], int n, int k);
int find_diag(double a[][N], int n, int m, double el);
int func_rand(int b[][M]);
int func_transp(int b[][M], int c[][M]);
int sum_stolb2(int b[][M]);
int sum_stroka3(int b[][M]);
int kol_stroka1(int b[][M]);
int kol_stolb2(int b[][M]);
double sred_stolb3(int b[][M], int* kol);
double sred_stroka4(int b[][M], int* kol);
int sum_stroka5(int b[][M]);
int pary_stroka(int b[][M]);
int pary_stolb(int b[][M]);
int max_koord(int b[][M], int* jmax);

int main()
{
    setlocale(LC_ALL, "Rus");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned)time(NULL));
    double a[N][N], el, sred;
    int b[M][M], c[M][M];
    int n, m, i, j, k, choice, kol, p1, p2, imax, jmax;
    char s[20], bukva;

    printf("Задание 1\n");
    printf("Введите количество строк и столбцов (от 2 до %d): ", N);
    scanf("%d%d", &n, &m);
    if (n < 2 || n > N || m < 2 || m > N)
    {
        printf("Ошибка: размеры от 2 до %d\n", N);
        return 0;
    }

    do
    {
        printf("\n1 - сумма индексов\n");
        printf("2 - буква по номеру столбца\n");
        printf("3 - целая часть i, дробная j\n");
        printf("4 - отношение номера строки к номеру столбца\n");
        printf("5 - случайное вещественное\n");
        printf("6 - единицы - номер строки, тысячи - номер столбца\n");
        printf("0 - перейти к заданию 2\n");
        printf("Ваш выбор: ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 6)
        {
            for (i = 0; i < n; i++)
                for (j = 0; j < m; j++)
                    a[i][j] = func_element(choice, i, j);

            printf("\n    ");
            for (j = 0; j < m; j++)
                printf("%8d", j);
            printf("\n");
            for (i = 0; i < n; i++)
            {
                printf("%4d", i);
                for (j = 0; j < m; j++)
                    printf("%8s", func_tekst(a[i][j], choice, s));
                printf("\n");
            }

            printf("Правый верхний: %s\n", func_tekst(a[0][m - 1], choice, s));
            printf("Левый нижний: %s\n", func_tekst(a[n - 1][0], choice, s));
            printf("Правый нижний: %s\n", func_tekst(a[n - 1][m - 1], choice, s));
            printf("Левый верхний: %s\n", func_tekst(a[0][0], choice, s));
            printf("Во второй строке: %s\n", func_tekst(a[1][0], choice, s));
            printf("В предпоследнем столбце: %s\n", func_tekst(a[0][m - 2], choice, s));

            printf("Индекс строки для поиска минимума: ");
            scanf("%d", &k);
            if (k < 0 || k >= n) printf("Нет такой строки\n");
            else
            {
                j = min_stroka(a, m, k);
                printf("Минимум a[%d][%d] = %s\n", k, j, func_tekst(a[k][j], choice, s));
            }

            printf("Индекс столбца для поиска максимума: ");
            scanf("%d", &k);
            if (k < 0 || k >= m) printf("Нет такого столбца\n");
            else
            {
                i = max_stolb(a, n, k);
                printf("Максимум a[%d][%d] = %s\n", i, k, func_tekst(a[i][k], choice, s));
            }

            printf("Какое значение найти на диагонали: ");
            if (choice == 2)
            {
                scanf(" %c", &bukva);
                el = bukva;
            }
            else scanf("%lf", &el);
            k = find_diag(a, n, m, el);
            if (k == -1) printf("На диагонали такого значения нет\n");
            else printf("Найдено: a[%d][%d]\n", k, k);
        }
        else if (choice != 0) printf("Нет такого пункта\n");
    } while (choice != 0);

    printf("\nЗадание 2\n");
    func_rand(b);
    func_transp(b, c);
    printf("Исходный массив:\n");
    for (i = 0; i < M; i++)
    {
        for (j = 0; j < M; j++)
            printf("%5d", b[i][j]);
        printf("\n");
    }
    printf("Транспонированный массив:\n");
    for (i = 0; i < M; i++)
    {
        for (j = 0; j < M; j++)
            printf("%5d", c[i][j]);
        printf("\n");
    }

    printf("\nСумма элементов 2 столбца, больших 10: %d\n", sum_stolb2(b));
    printf("Сумма элементов 3 строки, не больше 25: %d\n", sum_stroka3(b));
    printf("Количество ненулевых в 1 строке: %d\n", kol_stroka1(b));
    printf("Количество элементов 2 столбца, меньших -5: %d\n", kol_stolb2(b));
    sred = sred_stolb3(b, &kol);
    if (kol == 0) printf("В 3 столбце нет четных\n");
    else printf("Среднее четных в 3 столбце: %.2lf\n", sred);
    sred = sred_stroka4(b, &kol);
    if (kol == 0) printf("В 4 строке нет кратных трем\n");
    else printf("Среднее кратных трем в 4 строке: %.2lf\n", sred);
    printf("Сумма отрицательных в 5 строке: %d\n", sum_stroka5(b));

    p1 = pary_stroka(b);
    p2 = pary_stolb(b);
    printf("\nПар одинаковых соседей в строках: %d\n", p1);
    printf("Пар одинаковых соседей в столбцах: %d\n", p2);
    printf("Пар в строках и столбцах вместе: %d\n", p1 + p2);

    imax = max_koord(b, &jmax);
    printf("\nМаксимум b[%d][%d] = %d\n", imax, jmax, b[imax][jmax]);

    return 0;
}

double func_element(int type, int i, int j)
{
    double x = 0;
    switch (type)
    {
    case 1: x = i + j; break;
    case 2: x = 'A' + j; break;
    case 3: x = i + j / 10.0; break;
    case 4: x = (double)(i + 1) / (j + 1); break;
    case 5: x = (i + 1) + (double)rand() / RAND_MAX * (j + 2 - (i + 1)); break;
    case 6: x = (j + 1) * 1000 + (i + 1); break;
    }
    return x;
}

char* func_tekst(double x, int type, char* s)
{
    if (type == 2) sprintf(s, "%c", (int)x);
    else if (type == 1 || type == 6) sprintf(s, "%.0lf", x);
    else sprintf(s, "%.2lf", x);
    return s;
}

int min_stroka(double a[][N], int m, int k)
{
    int j, jmin = 0;
    for (j = 1; j < m; j++)
        if (a[k][j] < a[k][jmin])
            jmin = j;
    return jmin;
}

int max_stolb(double a[][N], int n, int k)
{
    int i, imax = 0;
    for (i = 1; i < n; i++)
        if (a[i][k] > a[imax][k])
            imax = i;
    return imax;
}

int find_diag(double a[][N], int n, int m, double el)
{
    int i = 0;
    while (i < n && i < m && fabs(a[i][i] - el) >= 0.006)
        i++;
    if (i == n || i == m) i = -1;
    return i;
}

int func_rand(int b[][M])
{
    int i, j;
    for (i = 0; i < M; i++)
        for (j = 0; j < M; j++)
            b[i][j] = rand() % 21 - 10;
    return M * M;
}

int func_transp(int b[][M], int c[][M])
{
    int i, j;
    for (i = 0; i < M; i++)
        for (j = 0; j < M; j++)
            c[j][i] = b[i][j];
    return M * M;
}

int sum_stolb2(int b[][M])
{
    int i, sum = 0;
    for (i = 0; i < M; i++)
        if (b[i][1] > 10) sum += b[i][1];
    return sum;
}

int sum_stroka3(int b[][M])
{
    int j, sum = 0;
    for (j = 0; j < M; j++)
        if (b[2][j] <= 25) sum += b[2][j];
    return sum;
}

int kol_stroka1(int b[][M])
{
    int j, kol = 0;
    for (j = 0; j < M; j++)
        if (b[0][j] != 0) kol++;
    return kol;
}

int kol_stolb2(int b[][M])
{
    int i, kol = 0;
    for (i = 0; i < M; i++)
        if (b[i][1] < -5) kol++;
    return kol;
}

double sred_stolb3(int b[][M], int* kol)
{
    int i;
    double sum = 0;
    *kol = 0;
    for (i = 0; i < M; i++)
        if (b[i][2] % 2 == 0)
        {
            sum += b[i][2];
            (*kol)++;
        }
    if (*kol > 0) sum = sum / *kol;
    return sum;
}

double sred_stroka4(int b[][M], int* kol)
{
    int j;
    double sum = 0;
    *kol = 0;
    for (j = 0; j < M; j++)
        if (b[3][j] % 3 == 0)
        {
            sum += b[3][j];
            (*kol)++;
        }
    if (*kol > 0) sum = sum / *kol;
    return sum;
}

int sum_stroka5(int b[][M])
{
    int j, sum = 0;
    for (j = 0; j < M; j++)
        if (b[4][j] < 0) sum += b[4][j];
    return sum;
}

int pary_stroka(int b[][M])
{
    int i, j, kol = 0;
    for (i = 0; i < M; i++)
        for (j = 0; j < M - 1; j++)
            if (b[i][j] == b[i][j + 1]) kol++;
    return kol;
}

int pary_stolb(int b[][M])
{
    int i, j, kol = 0;
    for (i = 0; i < M - 1; i++)
        for (j = 0; j < M; j++)
            if (b[i][j] == b[i + 1][j]) kol++;
    return kol;
}

int max_koord(int b[][M], int* jmax)
{
    int i, j, imax = 0;
    *jmax = 0;
    for (j = 0; j < M; j++)
        for (i = 0; i < M; i++)
            if (b[i][j] > b[imax][*jmax] || (b[i][j] == b[imax][*jmax] && j == *jmax))
            {
                imax = i;
                *jmax = j;
            }
    return imax;
}
