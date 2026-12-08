/*
 * Автор: Нетёсова М.С., группа бИД-261
 * Содержит главную функцию и реализацию курсового проекта
 * по вычислению, табулированию и построению графиков функций Y(x) и V(x).
 *
 * Y(x) = cos(PI*x)/x + x*sin(PI*x)
 *
 *        | sqrt(|x|),          x < 0
 * V(x) = | x/(1+x) - 2*x,      0 <= x <= 1
 *        | |3-x|/(1+x),        x > 1
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>

#define PI 3.14159265358979323846
#define WIDTH 60
#define NMAX 100

double func_y(double x);
double func_v(double x);
double calc_one(double (*f)(double), double x);
int calc_tab(double (*f)(double), double xmin, double xmax, double dx, int type, double mas_x[], double mas_y[]);
void calc_mas(double (*f)(double), double mas_x[], double mas_y[], int n);
void task3(int mas_int[], int n, int *kol, int *sum);

int main(void)
{
    int choice, f_num, type, n, i, j, kol, sum, pos, axis_pos, flag, show_tab;
    int mas_int[NMAX];
    double x, y, xmin, xmax, dx, ymin, ymax;
    double mas_x[NMAX], mas_y[NMAX];
    double (*f)(double);
    const char *name;

    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));

    do
    {
        show_tab = 0;

        printf("\n1 - Вычислить в точке\n2 - Таблица значений\n3 - График\n");
        printf("4 - Массив аргументов (ПЗ 2)\n5 - Массив целых чисел (ПЗ 3)\n0 - Выход\nВыбор: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("Ошибка ввода\n");
            choice = -1;
            continue;
        }
        if (choice == 0) break;
        if (choice < 1 || choice > 5)
        {
            printf("Нет такого пункта\n");
            continue;
        }

        if (choice == 5)
        {
            printf("Сколько целых чисел (1..%d): ", NMAX);
            if (scanf("%d", &n) != 1 || n < 1 || n > NMAX)
            {
                while (getchar() != '\n');
                printf("Ошибка ввода\n");
                continue;
            }
            for (i = 0; i < n; i++)
            {
                printf("a[%d] = ", i);
                if (scanf("%d", &mas_int[i]) != 1)
                {
                    while (getchar() != '\n');
                    n = 0;
                    break;
                }
            }
            if (n == 0)
            {
                printf("Ошибка ввода\n");
                continue;
            }
            task3(mas_int, n, &kol, &sum);
            printf("Количество (кратны 5, не кратны 7): %d\nСумма: %d\n", kol, sum);
            continue;
        }

        printf("Функция (1 - Y(x), 2 - V(x)): ");
        if (scanf("%d", &f_num) != 1 || (f_num != 1 && f_num != 2))
        {
            while (getchar() != '\n');
            printf("Ошибка выбора функции\n");
            continue;
        }

        f = (f_num == 1) ? func_y : func_v;
        name = (f_num == 1) ? "Y(x)" : "V(x)";

        if (choice == 1)
        {
            printf("Введите x: ");
            if (scanf("%lf", &x) != 1)
            {
                while (getchar() != '\n');
                printf("Ошибка ввода\n");
                continue;
            }
            y = calc_one(f, x);
            if (isnan(y)) printf("Функция не определена\n");
            else printf("%s = %.6f\n", name, y);
        }
        else if (choice == 2 || choice == 3)
        {
            type = 1;
            if (choice == 2)
            {
                printf("1 - [a;b], 2 - (a;b), 3 - [a;b), 4 - (a;b]: ");
                if (scanf("%d", &type) != 1 || type < 1 || type > 4)
                {
                    while (getchar() != '\n');
                    printf("Ошибка ввода\n");
                    continue;
                }
            }

            printf("Введите xmin, xmax, dx: ");
            if (scanf("%lf %lf %lf", &xmin, &xmax, &dx) != 3 || xmin >= xmax || dx <= 0.0)
            {
                while (getchar() != '\n');
                printf("Ошибка ввода промежутка\n");
                continue;
            }

            n = calc_tab(f, xmin, xmax, dx, type, mas_x, mas_y);
            if (n == -1)
            {
                printf("Превышена вместимость массива (%d). Увеличьте шаг dx\n", NMAX);
                continue;
            }

            if (choice == 2) show_tab = 1;
            else
            {
                ymin = 1e9;
                ymax = -1e9;
                flag = 0;
                for (i = 0; i < n; i++)
                {
                    if (!isnan(mas_y[i]))
                    {
                        flag = 1;
                        if (mas_y[i] < ymin) ymin = mas_y[i];
                        if (mas_y[i] > ymax) ymax = mas_y[i];
                    }
                }
                if (flag == 0)
                {
                    printf("Функция не определена на промежутке\n");
                    continue;
                }
                if (ymax - ymin < 1e-6)
                {
                    ymin -= 1.0;
                    ymax += 1.0;
                }
                axis_pos = (ymin <= 0.0 && ymax >= 0.0)
                    ? (int)((0.0 - ymin) / (ymax - ymin) * (WIDTH - 1) + 0.5) : -1;

                printf("\nГрафик %s (ось X вниз, ось Y вправо)\nY от %.3f до %.3f\n\n", name, ymin, ymax);
                for (i = 0; i < n; i++)
                {
                    printf("%8.3f :", mas_x[i]);
                    if (isnan(mas_y[i]))
                    {
                        printf("\n");
                        continue;
                    }
                    pos = (int)((mas_y[i] - ymin) / (ymax - ymin) * (WIDTH - 1) + 0.5);
                    if (pos < 0) pos = 0;
                    if (pos >= WIDTH) pos = WIDTH - 1;
                    for (j = 0; j < WIDTH; j++)
                    {
                        if (j == pos) printf("*");
                        else if (j == axis_pos) printf("|");
                        else printf(" ");
                    }
                    printf("\n");
                }
                printf("          ");
                for (j = 0; j < WIDTH; j++) printf((j == axis_pos) ? "|" : "-");
                printf("\n");
            }
        }
        else if (choice == 4)
        {
            printf("1 - С клавиатуры\n2 - 10 чисел (xmin + i*dx)\n3 - Случайные\nВыбор: ");
            if (scanf("%d", &type) != 1 || type < 1 || type > 3)
            {
                while (getchar() != '\n');
                printf("Ошибка ввода\n");
                continue;
            }

            if (type == 1)
            {
                printf("Сколько элементов (1..%d): ", NMAX);
                if (scanf("%d", &n) != 1 || n < 1 || n > NMAX)
                {
                    while (getchar() != '\n');
                    printf("Ошибка ввода\n");
                    continue;
                }
                for (i = 0; i < n; i++)
                {
                    printf("x[%d] = ", i);
                    if (scanf("%lf", &mas_x[i]) != 1)
                    {
                        while (getchar() != '\n');
                        n = 0;
                        break;
                    }
                }
                if (n == 0)
                {
                    printf("Ошибка ввода\n");
                    continue;
                }
            }
            else if (type == 2)
            {
                printf("Введите xmin и dx: ");
                if (scanf("%lf %lf", &xmin, &dx) != 2)
                {
                    while (getchar() != '\n');
                    printf("Ошибка ввода\n");
                    continue;
                }
                n = 10;
                for (i = 0; i < n; i++) mas_x[i] = xmin + i * dx;
            }
            else
            {
                printf("Сколько элементов (1..%d): ", NMAX);
                if (scanf("%d", &n) != 1 || n < 1 || n > NMAX)
                {
                    while (getchar() != '\n');
                    printf("Ошибка ввода\n");
                    continue;
                }
                printf("Введите xmin и xmax: ");
                if (scanf("%lf %lf", &xmin, &xmax) != 2 || xmin >= xmax)
                {
                    while (getchar() != '\n');
                    printf("Ошибка ввода\n");
                    continue;
                }
                for (i = 0; i < n; i++) mas_x[i] = xmin + (double)rand() / RAND_MAX * (xmax - xmin);
            }

            calc_mas(f, mas_x, mas_y, n);
            show_tab = 1;
        }

        if (show_tab == 1)
        {
            printf("\n+------------+-----------------+\n|     X      | %-15s |\n+------------+-----------------+\n", name);
            for (i = 0; i < n; i++)
            {
                if (isnan(mas_y[i])) printf("| %10.4f | %15s |\n", mas_x[i], "не определена");
                else printf("| %10.4f | %15.6f |\n", mas_x[i], mas_y[i]);
            }
            printf("+------------+-----------------+\n");
        }
    } while (choice != 0);

    return 0;
}

double func_y(double x)
{
    if (fabs(x) < 1e-6) return NAN;
    return cos(PI * x) / x + x * sin(PI * x);
}

double func_v(double x)
{
    if (x < 0.0) return sqrt(fabs(x));
    else if (x <= 1.0) return x / (1.0 + x) - 2.0 * x;
    else return fabs(3.0 - x) / (1.0 + x);
}

double calc_one(double (*f)(double), double x)
{
    return f(x);
}

int calc_tab(double (*f)(double), double xmin, double xmax, double dx, int type, double mas_x[], double mas_y[])
{
    int n = 0, step = 0;
    double x;

    while (1)
    {
        x = xmin + step * dx;
        if (x > xmax + 1e-6) break;
        step++;

        if ((type == 2 || type == 4) && fabs(x - xmin) < 1e-6) continue;
        if ((type == 2 || type == 3) && fabs(x - xmax) < 1e-6) continue;

        if (n >= NMAX) return -1;

        mas_x[n] = x;
        mas_y[n] = f(x);
        n++;
    }
    return n;
}

void calc_mas(double (*f)(double), double mas_x[], double mas_y[], int n)
{
    int i;
    for (i = 0; i < n; i++) mas_y[i] = f(mas_x[i]);
}

void task3(int mas_int[], int n, int *kol, int *sum)
{
    int i;
    *kol = 0;
    *sum = 0;

    for (i = 0; i < n; i++)
    {
        if (mas_int[i] % 5 == 0 && mas_int[i] % 7 != 0)
        {
            (*kol)++;
            (*sum) += mas_int[i];
        }
    }
}
