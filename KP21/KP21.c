#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>

#define PI 3.14159265358979323846
#define WIDTH 60
#define MAX_N 100
#define TEN_N 10
#define NAME_LEN 256

double f1(double x);
double f2(double x);
double eval_f(int fn, double x);
int make_tab(int fn, double a, double b, double h, int mode, double mx[], double my[]);
void make_arr(int fn, double mx[], double my[], int n);
void show_tab(const char *fname, double mx[], double my[], int n);
void show_plot(const char *fname, double mx[], double my[], int n);
int read_x_file(const char *name, double *x);
int save_tab_file(const char *name, const char *fname, double mx[], double my[], int n);
int max_val(double my[], int n, double *res);
int find_x(double mx[], double my[], int n, double target, double eps, double *res);
void ind_task(double my[], int n, int *kol, int *sum);
void flush_in(void);
void menu_pz3(int fn, const char *fname, double mx[], double my[], int n);

int main(void)
{
    int cmd;
    int fn = 1;
    int mode;
    int n = 0;
    int i;
    double x;
    double y;
    double a;
    double b;
    double h;
    double mx[MAX_N];
    double my[MAX_N];
    const char *fname = "F1(x)";

    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));

    do
    {
        printf("\n1 - F1(x) в точке\n");
        printf("2 - F2(x) в точке\n");
        printf("3 - Таблица F1(x)\n");
        printf("4 - Таблица F2(x)\n");
        printf("5 - График F1(x) или F2(x)\n");
        printf("6 - Набор/последовательность x (ПЗ 2)\n");
        printf("7 - Доп. опции (ПЗ 3)\n");
        printf("0 - Выход\n");
        printf("Выбор: ");

        if (scanf("%d", &cmd) != 1)
        {
            flush_in();
            cmd = -1;
            continue;
        }

        if (cmd == 0)
        {
            break;
        }

        if (cmd == 1 || cmd == 2)
        {
            fn = cmd;
            fname = (fn == 1) ? "F1(x)" : "F2(x)";
            printf("Введите x: ");
            if (scanf("%lf", &x) == 1)
            {
                y = eval_f(fn, x);
                if (isnan(y))
                {
                    printf("Не определена\n");
                }
                else
                {
                    printf("%s = %.6f\n", fname, y);
                }
            }
            else
            {
                flush_in();
            }
        }
        else if (cmd == 3 || cmd == 4)
        {
            fn = (cmd == 3) ? 1 : 2;
            fname = (fn == 1) ? "F1(x)" : "F2(x)";
            printf("Вид (1-[a;b], 2-(a;b), 3-[a;b), 4-(a;b]): ");
            scanf("%d", &mode);
            printf("Введите a, b, h: ");
            if (scanf("%lf %lf %lf", &a, &b, &h) == 3 && a < b && h > 0.0)
            {
                n = make_tab(fn, a, b, h, mode, mx, my);
                show_tab(fname, mx, my, n);
            }
            else
            {
                flush_in();
            }
        }
        else if (cmd == 5)
        {
            printf("Функция (1 - F1, 2 - F2): ");
            scanf("%d", &fn);
            fname = (fn == 1) ? "F1(x)" : "F2(x)";
            printf("Введите a, b, h: ");
            if (scanf("%lf %lf %lf", &a, &b, &h) == 3 && a < b && h > 0.0)
            {
                n = make_tab(fn, a, b, h, 1, mx, my);
                show_plot(fname, mx, my, n);
            }
            else
            {
                flush_in();
            }
        }
        else if (cmd == 6)
        {
            printf("Функция (1 - F1, 2 - F2): ");
            scanf("%d", &fn);
            fname = (fn == 1) ? "F1(x)" : "F2(x)";
            printf("1 - с клавиатуры, 2 - шаг от a (10 шт.), 3 - N случайных: ");
            scanf("%d", &mode);

            if (mode == 1)
            {
                printf("Кол-во (1..%d): ", MAX_N);
                scanf("%d", &n);
                for (i = 0; i < n; i++)
                {
                    printf("x[%d] = ", i);
                    scanf("%lf", &mx[i]);
                }
            }
            else if (mode == 2)
            {
                printf("Введите a и h: ");
                scanf("%lf %lf", &a, &h);
                n = TEN_N;
                for (i = 0; i < n; i++)
                {
                    mx[i] = a + i * h;
                }
            }
            else if (mode == 3)
            {
                printf("Кол-во N (1..%d): ", MAX_N);
                scanf("%d", &n);
                printf("Введите a и b: ");
                scanf("%lf %lf", &a, &b);
                for (i = 0; i < n; i++)
                {
                    mx[i] = a + ((double)rand() / (double)RAND_MAX) * (b - a);
                }
            }

            make_arr(fn, mx, my, n);
            show_tab(fname, mx, my, n);
        }
        else if (cmd == 7)
        {
            printf("Функция (1 - F1, 2 - F2): ");
            scanf("%d", &fn);
            fname = (fn == 1) ? "F1(x)" : "F2(x)";
            menu_pz3(fn, fname, mx, my, n);
        }
    } while (cmd != 0);

    return 0;
}

void flush_in(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

double f1(double x)
{
    if (fabs(x) < 1e-6)
    {
        return NAN;
    }
    return cos(PI * x) / x + x * sin(PI * x);
}

double f2(double x)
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

double eval_f(int fn, double x)
{
    if (fn == 1)
    {
        return f1(x);
    }
    return f2(x);
}

int make_tab(int fn, double a, double b, double h, int mode, double mx[], double my[])
{
    int n = 0;
    int step = 0;
    double x;

    while (n < MAX_N)
    {
        x = a + step * h;
        if (x > b + 1e-6)
        {
            break;
        }
        step++;

        if ((mode == 2 || mode == 4) && fabs(x - a) < 1e-6)
        {
            continue;
        }
        if ((mode == 2 || mode == 3) && fabs(x - b) < 1e-6)
        {
            continue;
        }

        mx[n] = x;
        my[n] = eval_f(fn, x);
        n++;
    }
    return n;
}

void make_arr(int fn, double mx[], double my[], int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        my[i] = eval_f(fn, mx[i]);
    }
}

void show_tab(const char *fname, double mx[], double my[], int n)
{
    int i;

    printf("\n+------------+-----------------+\n");
    printf("|     X      | %-15s |\n", fname);
    printf("+------------+-----------------+\n");
    for (i = 0; i < n; i++)
    {
        if (isnan(my[i]))
        {
            printf("| %10.4f | %15s |\n", mx[i], "не определена");
        }
        else
        {
            printf("| %10.4f | %15.6f |\n", mx[i], my[i]);
        }
    }
    printf("+------------+-----------------+\n");
}

void show_plot(const char *fname, double mx[], double my[], int n)
{
    double ymin = 1e9;
    double ymax = -1e9;
    int i;
    int j;
    int pos;
    int axis = -1;
    int ok = 0;

    for (i = 0; i < n; i++)
    {
        if (!isnan(my[i]))
        {
            ok = 1;
            if (my[i] < ymin)
            {
                ymin = my[i];
            }
            if (my[i] > ymax)
            {
                ymax = my[i];
            }
        }
    }
    if (!ok)
    {
        printf("Нет точек\n");
        return;
    }
    if (ymax - ymin < 1e-6)
    {
        ymin -= 1.0;
        ymax += 1.0;
    }
    if (ymin <= 0.0 && ymax >= 0.0)
    {
        axis = (int)((0.0 - ymin) / (ymax - ymin) * (WIDTH - 1) + 0.5);
    }

    printf("\nГрафик %s (Y: %.3f .. %.3f)\n", fname, ymin, ymax);
    for (i = 0; i < n; i++)
    {
        printf("%8.3f :", mx[i]);
        if (!isnan(my[i]))
        {
            pos = (int)((my[i] - ymin) / (ymax - ymin) * (WIDTH - 1) + 0.5);
            for (j = 0; j < WIDTH; j++)
            {
                if (j == pos)
                {
                    printf("*");
                }
                else if (j == axis)
                {
                    printf("|");
                }
                else
                {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

int read_x_file(const char *name, double *x)
{
    FILE *fp = fopen(name, "r");
    int ok = 0;

    if (fp != NULL)
    {
        if (fscanf(fp, "%lf", x) == 1)
        {
            ok = 1;
        }
        fclose(fp);
    }
    return ok;
}

int save_tab_file(const char *name, const char *fname, double mx[], double my[], int n)
{
    FILE *fp = fopen(name, "w");
    int i;

    if (fp == NULL)
    {
        return 0;
    }
    fprintf(fp, "X\t%s\n", fname);
    for (i = 0; i < n; i++)
    {
        if (isnan(my[i]))
        {
            fprintf(fp, "%.4f\tне определена\n", mx[i]);
        }
        else
        {
            fprintf(fp, "%.4f\t%.6f\n", mx[i], my[i]);
        }
    }
    fclose(fp);
    return 1;
}

int max_val(double my[], int n, double *res)
{
    int i;
    int ok = 0;

    for (i = 0; i < n; i++)
    {
        if (!isnan(my[i]) && (!ok || my[i] > *res))
        {
            *res = my[i];
            ok = 1;
        }
    }
    return ok;
}

int find_x(double mx[], double my[], int n, double target, double eps, double *res)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (!isnan(my[i]) && fabs(my[i] - target) <= eps)
        {
            *res = mx[i];
            return 1;
        }
    }
    return 0;
}

void ind_task(double my[], int n, int *kol, int *sum)
{
    int i;
    int v;

    *kol = 0;
    *sum = 0;
    for (i = 0; i < n; i++)
    {
        if (!isnan(my[i]))
        {
            v = (int)my[i];
            if (v % 5 == 0 && v % 7 != 0)
            {
                (*kol)++;
                (*sum) += v;
            }
        }
    }
}

void menu_pz3(int fn, const char *fname, double mx[], double my[], int n)
{
    int opt;
    char name[NAME_LEN];
    double x;
    double y;
    double target;
    double eps;
    int kol;
    int sum;

    do
    {
        printf("\n1 - Чтение x из файла\n");
        printf("2 - Вывод таблицы в файл\n");
        printf("3 - Максимум функции\n");
        printf("4 - Поиск x по значению функции\n");
        printf("6 - Индивидуальное задание\n");
        printf("7 - Назад\n");
        printf("Выбор: ");

        if (scanf("%d", &opt) != 1)
        {
            flush_in();
            opt = -1;
            continue;
        }

        if (opt == 1)
        {
            printf("Имя файла: ");
            scanf("%255s", name);
            if (read_x_file(name, &x))
            {
                y = eval_f(fn, x);
                printf("x = %.4f, %s = %.6f\n", x, fname, y);
            }
        }
        else if (opt == 2)
        {
            printf("Имя файла: ");
            scanf("%255s", name);
            if (save_tab_file(name, fname, mx, my, n))
            {
                printf("Сохранено\n");
            }
        }
        else if (opt == 3)
        {
            if (max_val(my, n, &y))
            {
                printf("Максимум: %.6f\n", y);
            }
        }
        else if (opt == 4)
        {
            printf("Введите y и eps: ");
            scanf("%lf %lf", &target, &eps);
            if (find_x(mx, my, n, target, eps, &x))
            {
                printf("x = %.6f\n", x);
            }
        }
        else if (opt == 6)
        {
            ind_task(my, n, &kol, &sum);
            printf("Кол-во: %d, сумма: %d\n", kol, sum);
        }
    } while (opt != 7);
}
