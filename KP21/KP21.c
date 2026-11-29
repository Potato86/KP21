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
void task3(double mas_y[], int n, int *kol, int *sum);

void print_table(const char *name, double mas_x[], double mas_y[], int n);
void draw_graph(const char *name, double mas_x[], double mas_y[], int n);

int main()
{
    int choice, f_num, type, n, i, kol, sum;
    double x, y, xmin, xmax, dx;
    double mas_x[NMAX], mas_y[NMAX];
    double (*f)(double);
    const char *name;

    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    srand(time(NULL));

    do
    {
        printf("\n1 - Вычислить в точке\n");
        printf("2 - Таблица значений\n");
        printf("3 - График\n");
        printf("4 - Массив аргументов (ПЗ 2 и ПЗ 3)\n");
        printf("0 - Выход\n");
        printf("Выбор: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("Ошибка ввода\n");
            choice = -1;
            continue;
        }

        if (choice == 0)
        {
            break;
        }

        if (choice < 1 || choice > 4)
        {
            printf("Нет такого пункта\n");
            continue;
        }

        printf("Функция (1 - Y(x), 2 - V(x)): ");
        if (scanf("%d", &f_num) != 1 || (f_num != 1 && f_num != 2))
        {
            while (getchar() != '\n');
            printf("Ошибка выбора функции\n");
            continue;
        }

        if (f_num == 1)
        {
            f = func_y;
            name = "Y(x)";
        }
        else
        {
            f = func_v;
            name = "V(x)";
        }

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
            if (isnan(y))
            {
                printf("Функция не определена\n");
            }
            else
            {
                printf("%s = %.6f\n", name, y);
            }
        }
        else if (choice == 2)
        {
            printf("1 - [a;b], 2 - (a;b), 3 - [a;b), 4 - (a;b]: ");
            if (scanf("%d", &type) != 1 || type < 1 || type > 4)
            {
                while (getchar() != '\n');
                printf("Ошибка ввода\n");
                continue;
            }

            printf("Введите xmin, xmax, dx: ");
            if (scanf("%lf %lf %lf", &xmin, &xmax, &dx) != 3 || xmin >= xmax || dx <= 0)
            {
                while (getchar() != '\n');
                printf("Ошибка ввода промежутка\n");
                continue;
            }

            n = calc_tab(f, xmin, xmax, dx, type, mas_x, mas_y);
            print_table(name, mas_x, mas_y, n);
        }
        else if (choice == 3)
        {
            printf("Введите xmin, xmax, dx: ");
            if (scanf("%lf %lf %lf", &xmin, &xmax, &dx) != 3 || xmin >= xmax || dx <= 0)
            {
                while (getchar() != '\n');
                printf("Ошибка ввода промежутка\n");
                continue;
            }

            n = calc_tab(f, xmin, xmax, dx, 1, mas_x, mas_y);
            draw_graph(name, mas_x, mas_y, n);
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
                printf("Сколько элементов (1..100): ");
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
                for (i = 0; i < n; i++)
                {
                    mas_x[i] = xmin + i * dx;
                }
            }
            else
            {
                printf("Сколько элементов (1..100): ");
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
                for (i = 0; i < n; i++)
                {
                    mas_x[i] = xmin + (double)rand() / RAND_MAX * (xmax - xmin);
                }
            }

            calc_mas(f, mas_x, mas_y, n);
            print_table(name, mas_x, mas_y, n);

            task3(mas_y, n, &kol, &sum);
            printf("Количество (кратны 5, не кратны 7): %d\n", kol);
            printf("Сумма: %d\n", sum);
        }
    } while (choice != 0);

    return 0;
}

double func_y(double x)
{
    if (fabs(x) < 1e-6)
    {
        return NAN;
    }
    return cos(PI * x) / x + x * sin(PI * x);
}

double func_v(double x)
{
    if (x < 0.0)
    {
        return x / sqrt(fabs(x));
    }
    else if (x <= 1.0)
    {
        return x / (1.0 + x) - 2.0 * x;
    }
    else
    {
        return fabs(3.0 - x) / (1.0 + x);
    }
}

double calc_one(double (*f)(double), double x)
{
    return f(x);
}

int calc_tab(double (*f)(double), double xmin, double xmax, double dx, int type, double mas_x[], double mas_y[])
{
    int n = 0, step = 0;
    double x;

    while (n < NMAX)
    {
        x = xmin + step * dx;
        if (x > xmax + 1e-6)
        {
            break;
        }
        step++;

        if ((type == 2 || type == 4) && fabs(x - xmin) < 1e-6)
        {
            continue;
        }
        if ((type == 2 || type == 3) && fabs(x - xmax) < 1e-6)
        {
            continue;
        }

        mas_x[n] = x;
        mas_y[n] = f(x);
        n++;
    }
    return n;
}

void calc_mas(double (*f)(double), double mas_x[], double mas_y[], int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        mas_y[i] = f(mas_x[i]);
    }
}

void task3(double mas_y[], int n, int *kol, int *sum)
{
    int i, val;
    *kol = 0;
    *sum = 0;

    for (i = 0; i < n; i++)
    {
        if (!isnan(mas_y[i]))
        {
            val = (int)mas_y[i];
            if (val % 5 == 0 && val % 7 != 0)
            {
                (*kol)++;
                (*sum) += val;
            }
        }
    }
}

void print_table(const char *name, double mas_x[], double mas_y[], int n)
{
    int i;
    printf("\n+------------+-----------------+\n");
    printf("|     X      | %-15s |\n", name);
    printf("+------------+-----------------+\n");

    for (i = 0; i < n; i++)
    {
        if (isnan(mas_y[i]))
        {
            printf("| %10.4f | %15s |\n", mas_x[i], "не определена");
        }
        else
        {
            printf("| %10.4f | %15.6f |\n", mas_x[i], mas_y[i]);
        }
    }
    printf("+------------+-----------------+\n");
}

void draw_graph(const char *name, double mas_x[], double mas_y[], int n)
{
    double ymin = 1e9, ymax = -1e9;
    int i, j, pos, axis_pos, flag = 0;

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
        return;
    }

    if (ymax - ymin < 1e-6)
    {
        ymin -= 1.0;
        ymax += 1.0;
    }

    axis_pos = -1;
    if (ymin <= 0.0 && ymax >= 0.0)
    {
        axis_pos = (int)((0.0 - ymin) / (ymax - ymin) * (WIDTH - 1) + 0.5);
    }

    printf("\nГрафик %s (ось Х вниз, ось Y вправо)\n", name);
    printf("Y от %.3f до %.3f\n\n", ymin, ymax);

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
    for (j = 0; j < WIDTH; j++)
    {
        if (j == axis_pos) printf("|");
        else printf("-");
    }
    printf("\n");
}
