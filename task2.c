#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

#define EPS 1e-8
#define MAX_X 1000000.0
#define MAX_POINTS 1000
#define W 60
#define H 25

double Y(double x);
double V(double x);
int check_x(double x, double (*func)(double));
int input_number(const char *text, double *value);
double *tabl_func(double (*func)(double), double xmin, double xmax, double dx, int *size);
double *sort_func(double *x, int size, char c);
void print_array(double *x, int size);
void plot(double xmin, double xmax, double (*func)(double));

int main()
{
    double choice, xmin, xmax, dx, order, *values;
    int size;
    double (*func)(double);
    setlocale(LC_ALL, "ru_RU.UTF-8");
    setlocale(LC_NUMERIC, "C");
    printf("Курсовой проект. Вариант 20. Аргумент в радианах.\n");
    while (1)
    {
        if (!input_number("\n1 - Y(x), 2 - V(x), 0 - выход: ", &choice) || choice == 0)
            break;
        if (choice != 1 && choice != 2)
            continue;
        func = choice == 1 ? Y : V;
        if (!input_number("xmin: ", &xmin) || !input_number("xmax: ", &xmax) ||
            !input_number("dx: ", &dx))
            break;
        if (xmax - xmin < EPS || dx < EPS || (xmax - xmin) / dx + EPS >= MAX_POINTS)
        {
            printf("Ошибка интервала или шага (максимум 1000 точек).\n");
            continue;
        }
        values = tabl_func(func, xmin, xmax, dx, &size);
        if (values == NULL)
        {
            printf("Ошибка выделения памяти.\n");
            continue;
        }
        plot(xmin, xmax, func);
        printf("\nИсходный массив:\n");
        print_array(values, size);
        while (size > 0 && input_number("\n1 - возрастание, 2 - убывание, 0 - назад: ", &order) && order != 0)
        {
            if (order != 1 && order != 2)
                continue;
            sort_func(values, size, order == 1 ? '+' : '-');
            printf("Отсортированный массив:\n");
            print_array(values, size);
        }
        free(values);
    }
    return 0;
}

double Y(double x)
{
    return tan(x) - x * cos(3 * x);
}

double V(double x)
{
    if (x < 0)
        return (1 + x) / (1 + x * x);
    if (x < 1)
        return sqrt(1 + x / (1 + x));
    return 2 * fabs(sin(3 * x));
}

int check_x(double x, double (*func)(double))
{
    return x >= -MAX_X && x <= MAX_X && (func != Y || fabs(cos(x)) >= EPS);
}

int input_number(const char *text, double *value)
{
    int result, ch;
    while (1)
    {
        printf("%s", text);
        result = scanf("%lf", value);
        if (result == EOF)
            return 0;
        while ((ch = getchar()) != '\n' && ch != EOF)
            if (ch != ' ' && ch != '\t' && ch != '\r')
                result = 0;
        if (result == 1 && *value >= -MAX_X && *value <= MAX_X)
            return 1;
        printf("Введите корректное число (дробь через точку).\n");
        if (ch == EOF)
            return 0;
    }
}

// Табулирование и формирование массива допустимых значений.
double *tabl_func(double (*func)(double), double xmin, double xmax, double dx, int *size)
{
    int i, count = (int)((xmax - xmin) / dx + EPS) + 1;
    double x, *values = malloc(count * sizeof(double));
    *size = 0;
    if (values == NULL)
        return NULL;
    printf("\n%15s | %15s\n", "x", func == Y ? "Y(x)" : "V(x)");
    for (i = 0; i < count; i++)
    {
        x = xmin + i * dx;
        if (x > xmax)
            x = xmax;
        if (check_x(x, func))
        {
            values[*size] = func(x);
            printf("%15.8g | %15.6f\n", x, values[*size]);
            (*size)++;
        }
        else
            printf("%15.8g | %15s\n", x, "---");
    }
    return values;
}

// Сортировка
double *sort_func(double *x, int size, char c)
{
    int i, j;
    double temp;
    for (i = 0; i < size - 1; i++)
        for (j = 0; j < size - 1 - i; j++)
            if ((c == '+' && x[j] > x[j + 1]) || (c == '-' && x[j] < x[j + 1]))
            {
                temp = x[j];
                x[j] = x[j + 1];
                x[j + 1] = temp;
            }
    return x;
}

void print_array(double *x, int size)
{
    int i;
    if (size == 0)
        printf("Нет допустимых значений.\n");
    for (i = 0; i < size; i++)
        printf("%d: %.6f\n", i, x[i]);
}

// График в консоли
void plot(double xmin, double xmax, double (*func)(double))
{
    double y[W], x, ymin = 0, ymax = 0, hy, hx = (xmax - xmin) / (W - 1);
    int row[W], i, j, xz = -1, yz, points = 0;
    for (j = 0; j < W; j++)
    {
        x = j == W - 1 ? xmax : xmin + j * hx;
        row[j] = -1;
        if (!check_x(x, func))
            continue;
        y[j] = func(x);
        row[j] = 0;
        points++;
        if (y[j] < ymin)
            ymin = y[j];
        if (y[j] > ymax)
            ymax = y[j];
    }
    if (points == 0)
    {
        printf("Нет допустимых точек для графика.\n");
        return;
    }
    if (ymin == ymax)
    {
        ymin = -1;
        ymax = 1;
    }
    hy = (ymax - ymin) / (H - 1);
    yz = (int)(ymax / hy + 0.5);
    if (xmin <= 0 && xmax >= 0)
        xz = (int)(-xmin / hx + 0.5);
    for (j = 0; j < W; j++)
        if (row[j] != -1)
            row[j] = (int)((ymax - y[j]) / hy + 0.5);
    printf("\nГрафик %s:\n", func == Y ? "Y(x)" : "V(x)");
    for (i = 0; i < H; i++)
    {
        printf("%12.5g ", ymax - i * hy);
        for (j = 0; j < W; j++)
            putchar(row[j] == i ? '*' : i == yz && j == xz ? '+' : i == yz ? '-' : j == xz ? '|' : ' ');
        putchar('\n');
    }
    printf("x: от %.8g до %.8g\n", xmin, xmax);
}
