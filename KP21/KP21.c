/*
 * Курсовой проект по дисциплине: "Основы программирования и алгоритмизации"
 * Тема: Разработка программы анализа функций
 * Вариант: 21
 * Выполнила: студентка группы бИД-261 Нетёсова Маргарита Сергеевна
 * Проверила: Курипта О.В.
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>

#define PI 3.14159265
#define EPS 1e-6
#define WIDTH 50

double func_y(double x);
double func_v(double x);
int calc_tab(int f_num, double xmin, double xmax, double dx, int type, double *mas_x, double *mas_y);
int calc_mas(int f_num, double *mas_x, double *mas_y, int n);
double find_min(int f_num, double *mas_x, double *mas_y, int n);
double find_max(int f_num, double *mas_x, double *mas_y, int n);
int count_task3(int *mas_int, int n);
int sum_task3(int *mas_int, int n);

int main(void)
{
    int choice, f_num, type;
    int n, cap, i, j, k, pos, show_tab;
    int kol, sum;

    double x, xmin, xmax, dx;
    double ymin, ymax;

    double *mas_x;
    double *mas_y;
    int *mas_int;

    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    srand((unsigned)time(NULL));

    do
    {
        show_tab = 0;

        printf("\n1. Вычислить в точке\n");
        printf("2. Таблица значений\n");
        printf("3. График функции\n");
        printf("4. Массив аргументов (ПЗ 2)\n");
        printf("5. Массив целых чисел (ПЗ 3)\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Функция (1 - Y, 2 - V): ");
            scanf("%d", &f_num);
            printf("Введите x: ");
            scanf("%lf", &x);

            if (f_num == 1 && fabs(x) < EPS)
                printf("Точка вне ОДЗ\n");
            else if (f_num == 1)
                printf("Y(%.4lf) = %.4lf\n", x, func_y(x));
            else
                printf("V(%.4lf) = %.4lf\n", x, func_v(x));
            break;

        case 2:
            printf("Функция (1 - Y, 2 - V): ");
            scanf("%d", &f_num);
            printf("Вид (1 - [a;b], 2 - (a;b), 3 - [a;b), 4 - (a;b]): ");
            scanf("%d", &type);
            printf("Введите xmin, xmax, dx: ");
            scanf("%lf %lf %lf", &xmin, &xmax, &dx);

            if (xmin >= xmax || dx <= 0)
            {
                printf("Неверный интервал\n");
                break;
            }

            cap = (int)((xmax - xmin) / dx) + 2;
            mas_x = (double *)malloc(cap * sizeof(double));
            mas_y = (double *)malloc(cap * sizeof(double));

            n = calc_tab(f_num, xmin, xmax, dx, type, mas_x, mas_y);
            show_tab = 1;
            break;

        case 3:
            printf("Функция (1 - Y, 2 - V): ");
            scanf("%d", &f_num);
            printf("Введите xmin, xmax, dx: ");
            scanf("%lf %lf %lf", &xmin, &xmax, &dx);

            if (xmin >= xmax || dx <= 0)
            {
                printf("Неверный интервал\n");
                break;
            }

            cap = (int)((xmax - xmin) / dx) + 2;
            mas_x = (double *)malloc(cap * sizeof(double));
            mas_y = (double *)malloc(cap * sizeof(double));

            n = calc_tab(f_num, xmin, xmax, dx, 1, mas_x, mas_y);
            ymin = find_min(f_num, mas_x, mas_y, n);
            ymax = find_max(f_num, mas_x, mas_y, n);

            printf("\nГрафик (ymin = %.3lf, ymax = %.3lf)\n", ymin, ymax);
            for (i = 0; i < n; i++)
            {
                printf("%8.3lf | ", mas_x[i]);
                if (f_num == 1 && fabs(mas_x[i]) < EPS)
                    printf("вне ОДЗ\n");
                else
                {
                    if (ymax - ymin < EPS)
                        pos = 0;
                    else
                        pos = (int)((mas_y[i] - ymin) / (ymax - ymin) * (WIDTH - 1));
                    for (j = 0; j < pos; j++)
                        printf(" ");
                    printf("*\n");
                }
            }

            free(mas_x);
            free(mas_y);
            break;

        case 4:
            printf("Функция (1 - Y, 2 - V): ");
            scanf("%d", &f_num);
            printf("Способ (1 - вручную, 2 - 10 чисел, 3 - случайные): ");
            scanf("%d", &type);

            if (type == 2)
                n = 10;
            else
            {
                printf("Сколько элементов: ");
                scanf("%d", &n);
            }

            mas_x = (double *)malloc(n * sizeof(double));
            mas_y = (double *)malloc(n * sizeof(double));

            if (type == 1)
            {
                for (i = 0; i < n; i++)
                {
                    printf("x[%d] = ", i);
                    scanf("%lf", &mas_x[i]);
                }
            }
            else if (type == 2)
            {
                printf("Введите xmin и dx: ");
                scanf("%lf %lf", &xmin, &dx);
                for (i = 0; i < n; i++)
                    mas_x[i] = xmin + i * dx;
            }
            else
            {
                printf("Введите xmin и xmax: ");
                scanf("%lf %lf", &xmin, &xmax);
                for (i = 0; i < n; i++)
                    mas_x[i] = xmin + (double)rand() / RAND_MAX * (xmax - xmin);
            }

            k = calc_mas(f_num, mas_x, mas_y, n);
            printf("Точек в ОДЗ: %d\n", k);
            show_tab = 1;
            break;

        case 5:
            printf("Сколько целых чисел: ");
            scanf("%d", &n);
            mas_int = (int *)malloc(n * sizeof(int));
            for (i = 0; i < n; i++)
            {
                printf("a[%d] = ", i);
                scanf("%d", &mas_int[i]);
            }
            kol = count_task3(mas_int, n);
            sum = sum_task3(mas_int, n);
            printf("Количество (кратны 5, не кратны 7): %d\n", kol);
            printf("Сумма: %d\n", sum);
            free(mas_int);
            break;

        case 0:
            printf("Выход\n");
            break;

        default:
            printf("Нет такого пункта\n");
            break;
        }

        if (show_tab == 1)
        {
            printf("\n+------------+---------------+\n");
            printf("|     X      |     f(x)      |\n");
            printf("+------------+---------------+\n");
            for (i = 0; i < n; i++)
            {
                if (f_num == 1 && fabs(mas_x[i]) < EPS)
                    printf("| %10.4lf |    вне ОДЗ    |\n", mas_x[i]);
                else
                    printf("| %10.4lf | %13.4lf |\n", mas_x[i], mas_y[i]);
            }
            printf("+------------+---------------+\n");
            free(mas_x);
            free(mas_y);
        }
    } while (choice != 0);

    return 0;
}

double func_y(double x)
{
    if (fabs(x) < EPS)
        return 0.0;
    return cos(PI * x) / x + x * sin(PI * x);
}

double func_v(double x)
{
    if (x < 0.0)
        return sqrt(fabs(x));
    else if (x <= 1.0)
        return x / (1.0 + x) - 2.0 * x;
    else
        return fabs(3.0 - x) / (1.0 + x);
}

int calc_tab(int f_num, double xmin, double xmax, double dx, int type, double *mas_x, double *mas_y)
{
    int n = 0;
    double x_start, x_end, x;

    if (type == 2 || type == 4)
        x_start = xmin + dx;
    else
        x_start = xmin;

    if (type == 2 || type == 3)
        x_end = xmax - EPS;
    else
        x_end = xmax + EPS;

    x = x_start;
    while (x <= x_end)
    {
        mas_x[n] = x;
        if (f_num == 1)
            mas_y[n] = func_y(x);
        else
            mas_y[n] = func_v(x);
        n++;
        x = x_start + n * dx;
    }
    return n;
}

int calc_mas(int f_num, double *mas_x, double *mas_y, int n)
{
    int i, k = 0;

    for (i = 0; i < n; i++)
    {
        if (f_num == 1)
        {
            mas_y[i] = func_y(mas_x[i]);
            if (fabs(mas_x[i]) >= EPS)
                k++;
        }
        else
        {
            mas_y[i] = func_v(mas_x[i]);
            k++;
        }
    }
    return k;
}

double find_min(int f_num, double *mas_x, double *mas_y, int n)
{
    int i;
    double ymin = 1e9;

    for (i = 0; i < n; i++)
    {
        if (f_num == 1 && fabs(mas_x[i]) < EPS)
            continue;
        if (mas_y[i] < ymin)
            ymin = mas_y[i];
    }
    return ymin;
}

double find_max(int f_num, double *mas_x, double *mas_y, int n)
{
    int i;
    double ymax = -1e9;

    for (i = 0; i < n; i++)
    {
        if (f_num == 1 && fabs(mas_x[i]) < EPS)
            continue;
        if (mas_y[i] > ymax)
            ymax = mas_y[i];
    }
    return ymax;
}

int count_task3(int *mas_int, int n)
{
    int i, kol = 0;

    for (i = 0; i < n; i++)
    {
        if (mas_int[i] % 5 == 0 && mas_int[i] % 7 != 0)
            kol++;
    }
    return kol;
}

int sum_task3(int *mas_int, int n)
{
    int i, sum = 0;

    for (i = 0; i < n; i++)
    {
        if (mas_int[i] % 5 == 0 && mas_int[i] % 7 != 0)
            sum += mas_int[i];
    }
    return sum;
}
