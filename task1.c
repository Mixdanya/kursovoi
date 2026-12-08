#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define EPS 1e-8
#define MAX_X 1000000.0
#define MAX_POINTS 1000
#define SCREENW 60
#define SCREENH 25

double Y(double x);
double V(double x);
int check_x(double x, double (*func)(double));
int input_number(const char *text, double *value);
int input_int(const char *text, int *value, int min, int max);
int make_grid(double xmin, double xmax, double dx, int type, double *arguments);
int table(double *arguments, int count, double (*func)(double), double *values);
int plot(double xmin, double xmax, double *arguments, int count,
    double *values, int size, double (*func)(double), char screen[SCREENH][SCREENW],
    double *ymax, double *hy);

int main()
{
    double xmin, xmax, dx, x, ymax, hy;
    double arguments[MAX_POINTS], values[MAX_POINTS];
    int choice, action, type, count, size, i, j;
    char screen[SCREENH][SCREENW];
    double (*func)(double);
    setlocale(LC_ALL, "ru_RU.UTF-8");
    setlocale(LC_NUMERIC, "C");
    printf("Курсовой проект. Вариант 20. Подзадача 1. Аргумент в радианах.\n");
    while (1)
    {
        if (!input_int("\n1 - Y(x), 2 - V(x), 0 - выход: ", &choice, 0, 2) || choice == 0) break;
        func = choice == 1 ? Y : V;
        if (!input_int("1 - точка, 2 - таблица, 3 - график\n0 - назад: ", &action, 0, 3)) break;
        if (action == 0) continue;
        if (action == 1)
        {
            if (!input_number("Введите x: ", &x)) break;
            if (check_x(x, Y))
                printf("Y(x) = %.6f\n", Y(x));
            else
                printf("Y(x) = ---\n");
            printf("V(x) = %.6f\n", V(x));
            continue;
        }
        if (!input_number("Введите xmin: ", &xmin) ||
            !input_number("Введите xmax: ", &xmax) ||
            !input_number("Введите шаг dx: ", &dx) ||
            !input_int("1 - [a;b], 2 - (a;b), 3 - [a;b), 4 - (a;b]: ", &type, 1, 4))
            break;
        if (xmax - xmin < EPS || dx < EPS || (xmax - xmin) / dx + EPS >= MAX_POINTS)
        {
            printf("Ошибка интервала или шага (максимум 1000 точек).\n");
            continue;
        }
        count = make_grid(xmin, xmax, dx, type, arguments);
        if (count == 0)
        {
            printf("В промежутке нет узлов с заданным шагом.\n");
            continue;
        }
        size = table(arguments, count, func, values);
        if (action == 3)
        {
            if (plot(xmin, xmax, arguments, count, values, size, func, screen, &ymax, &hy))
            {
                printf("\nГрафик %s:\n", func == Y ? "Y(x)" : "V(x)");
                for (i = 0; i < SCREENH; i++)
                {
                    printf("%12.5g  ", ymax - i * hy);
                    for (j = 0; j < SCREENW; j++)
                        putchar(screen[i][j]);
                    putchar('\n');
                }
                printf("x: от %.10g до %.10g; * - точка графика\n", xmin, xmax);
            }
            else
                printf("Нет допустимых точек для графика.\n");
        }
        else
        {
            printf("\n%19s | %19s\n", "x", func == Y ? "Y(x)" : "V(x)");
            j = 0;
            for (i = 0; i < count; i++)
                if (check_x(arguments[i], func))
                    printf("%19.15g | %19.6f\n", arguments[i], values[j++]);
                else
                    printf("%19.15g | %19s\n", arguments[i], "---");
            if (size == 0) printf("Нет допустимых значений.\n");
            else printf("--- значение не определено или вне принятой точности.\n");
        }
    }
    return 0;
}

double Y(double x)
{
    return tan(x) - x * cos(3 * x);
}

double V(double x)
{
    if (x < 0) return (1 + x) / (1 + x * x);
    else if (x < 1)
        return sqrt(1 + x / (1 + x));
    else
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
        if (result == EOF) return 0;
        while ((ch = getchar()) != '\n' && ch != EOF)
            if (ch != ' ' && ch != '\t' && ch != '\r')
                result = 0;
        if (result == 1 && *value >= -MAX_X && *value <= MAX_X) return 1;
        printf("Введите корректное число (дробь через точку).\n");
        if (ch == EOF) return 0;
    }
}

int input_int(const char *text, int *value, int min, int max)
{
    double number;
    while (input_number(text, &number))
    {
        if (number >= min && number <= max && number == (int)number)
        {
            *value = (int)number;
            return 1;
        }
        printf("Введите целое число от %d до %d.\n", min, max);
    }
    return 0;
}

int make_grid(double xmin, double xmax, double dx, int type, double *arguments)
{
    double steps = (xmax - xmin) / dx, x;
    int i, count = 0;
    for (i = (type == 2 || type == 4); i <= (int)(steps + EPS); i++)
    {
        if ((type == 2 || type == 3) && i >= steps - EPS) break;
        x = xmin + i * dx;
        if (x > xmax) x = xmax;
        if ((type == 2 || type == 4) && x <= xmin) continue;
        if ((type == 2 || type == 3) && x >= xmax) break;
        arguments[count++] = x;
    }
    return count;
}

int table(double *arguments, int count, double (*func)(double), double *values)
{
    int i, size = 0;
    for (i = 0; i < count; i++)
        if (check_x(arguments[i], func))
            values[size++] = func(arguments[i]);
    return size;
}

int plot(double xmin, double xmax, double *arguments, int count,
    double *values, int size, double (*func)(double), char screen[SCREENH][SCREENW],
    double *ymax, double *hy)
{
    double ymin, hx = (xmax - xmin) / (SCREENW - 1);
    int i, j, xz = -1, yz = -1, row, col;
    if (size == 0) return 0;
    ymin = *ymax = values[0];
    for (i = 1; i < size; i++)
    {
        if (values[i] < ymin) ymin = values[i];
        if (values[i] > *ymax) *ymax = values[i];
    }
    if (*ymax == ymin)
    {
        ymin -= 1;
        *ymax += 1;
    }
    *hy = (*ymax - ymin) / (SCREENH - 1);
    if (ymin <= 0 && *ymax >= 0) yz = (int)(*ymax / *hy + 0.5);
    if (xmin <= 0 && xmax >= 0) xz = (int)(-xmin / hx + 0.5);
    for (i = 0; i < SCREENH; i++)
        for (j = 0; j < SCREENW; j++)
            screen[i][j] = i == yz && j == xz ? '+' : i == yz ? '-' : j == xz ? '|' : ' ';
    j = 0;
    for (i = 0; i < count; i++)
        if (check_x(arguments[i], func))
        {
            row = (int)((*ymax - values[j++]) / *hy + 0.5);
            col = (int)((arguments[i] - xmin) / hx + 0.5);
            if (row >= 0 && row < SCREENH && col >= 0 && col < SCREENW)
                screen[row][col] = '*';
        }
    return 1;
}
