#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define PI 3.14159265358979323846
#define WIDTH 60

double func_y(double x);
double func_v(double x);
int is_defined(int choice, double x);
void print_table(int choice, double xmin, double xmax, double dx);
void draw_graph(int choice, double xmin, double xmax, double dx);

int main() {
    setlocale(LC_CTYPE, "ru_RU.UTF-8");

    int choice, action;
    double xmin, xmax, dx;

    do {
        printf("\n1 - Y(x)\n2 - V(x)\n0 - выход\nВыбор: ");
        scanf("%d", &choice);

        if (choice == 0) break;
        if (choice != 1 && choice != 2) {
            printf("Нет такого пункта\n");
            continue;
        }

        printf("1 - таблица\n2 - график\nВыбор: ");
        scanf("%d", &action);

        printf("Введите xmin, xmax, dx: ");
        scanf("%lf %lf %lf", &xmin, &xmax, &dx);

        if (xmin >= xmax || dx <= 0) {
            printf("Ошибка ввода промежутка\n");
            continue;
        }

        if (action == 1) {
            print_table(choice, xmin, xmax, dx);
        }
        else if (action == 2) {
            draw_graph(choice, xmin, xmax, dx);
        }

    } while (choice != 0);

    return 0;
}

double func_y(double x) {
    return cos(PI * x) / x + x * sin(PI * x);
}

double func_v(double x) {
    if (x < 0.0) {
        return x / sqrt(fabs(x));
    }
    else if (x <= 1.0) {
        return x / (1.0 + x) - 2.0 * x;
    }
    else {
        return fabs(3.0 - x) / (1.0 + x);
    }
}

int is_defined(int choice, double x) {
    if (fabs(x) < 1e-6) return 0;
    if (choice == 2 && fabs(1.0 + x) < 1e-6) return 0;
    return 1;
}

void print_table(int choice, double xmin, double xmax, double dx) {
    double x, y;
    printf("\n+------------+-----------------+\n");
    printf("|      x     |      %s       |\n", (choice == 1) ? "Y(x)" : "V(x)");
    printf("+------------+-----------------+\n");

    for (x = xmin; x <= xmax + dx * 1e-6; x += dx) {
        if (!is_defined(choice, x)) {
            printf("| %10.4f | %15s |\n", x, "не определена");
        }
        else {
            y = (choice == 1) ? func_y(x) : func_v(x);
            printf("| %10.4f | %15.6f |\n", x, y);
        }
    }
    printf("+------------+-----------------+\n");
}

void draw_graph(int choice, double xmin, double xmax, double dx) {
    double x, y, ymin, ymax;
    int i, j, pos, axis_pos, count;

    ymin = 1e9;
    ymax = -1e9;

    for (x = xmin; x <= xmax + dx * 1e-6; x += dx) {
        if (is_defined(choice, x)) {
            y = (choice == 1) ? func_y(x) : func_v(x);
            if (y < ymin) ymin = y;
            if (y > ymax) ymax = y;
        }
    }

    if (ymin > ymax) {
        printf("Функция не определена на промежутке\n");
        return;
    }

    if (ymax - ymin < 1e-6) {
        ymin -= 1.0;
        ymax += 1.0;
    }

    axis_pos = -1;
    if (ymin <= 0.0 && ymax >= 0.0) {
        axis_pos = (int)((0.0 - ymin) / (ymax - ymin) * (WIDTH - 1) + 0.5);
    }

    printf("\nГрафик %s (ось X - вниз, ось Y - вправо)\n", (choice == 1) ? "Y(x)" : "V(x)");
    printf("y от %.3f до %.3f\n\n", ymin, ymax);

    count = (int)((xmax - xmin) / dx + 1.5);
    for (i = 0; i < count; i++) {
        x = xmin + i * dx;
        printf("%8.3f :", x);

        if (!is_defined(choice, x)) {
            printf("\n");
            continue;
        }

        y = (choice == 1) ? func_y(x) : func_v(x);
        pos = (int)((y - ymin) / (ymax - ymin) * (WIDTH - 1) + 0.5);

        if (pos < 0) pos = 0;
        if (pos >= WIDTH) pos = WIDTH - 1;

        for (j = 0; j < WIDTH; j++) {
            if (j == pos) {
                printf("*");
            }
            else if (j == axis_pos) {
                printf("|");
            }
            else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("        ");
    for (j = 0; j < WIDTH; j++) {
        if (j == axis_pos) printf("|");
        else printf("-");
    }
    printf("\n");
}
