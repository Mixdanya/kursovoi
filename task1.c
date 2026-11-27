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
int input_number(const char* message, double* number);
void table(double xmin, double xmax, double dx, int count, double (*func)(double));
void plot(double xmin, double xmax, double (*func)(double));

int main()
{
    double choice, xmin, xmax, dx, steps;
    int count;
    double (*func)(double);

    setlocale(LC_ALL, "ru_RU.UTF-8");
    setlocale(LC_NUMERIC, "C");

    printf("Курсовой проект. Вариант 20. Подзадача 1.\n");
    printf("Табулирование функций. Аргумент x в радианах.\n");
    printf("Дробные числа вводите через точку.\n");

    while (1)
    {
        printf("\n1. Y(x) = tan(x) - x * cos(3 * x)\n");
        printf("2. V(x) - кусочно-заданная функция\n");
        printf("0. Выход\n");

        if (!input_number("Выберите функцию: ", &choice))
            break;

        if (choice == 0)
            break;
        else if (choice == 1)
            func = Y;
        else if (choice == 2)
            func = V;
        else
        {
            printf("Нет такого пункта меню.\n");
            continue;
        }

        if (!input_number("Введите xmin: ", &xmin))
            break;
        if (!input_number("Введите xmax: ", &xmax))
            break;
        if (!input_number("Введите шаг dx: ", &dx))
            break;

        if (xmax - xmin < EPS || dx < EPS)
        {
            printf("Ошибка: xmax - xmin и dx должны быть не меньше %.8f.\n", EPS);
            continue;
        }

        steps = (xmax - xmin) / dx;
        if (steps + EPS >= MAX_POINTS)
        {
            printf("Слишком много точек. Увеличьте шаг (не более %d строк).\n", MAX_POINTS);
            continue;
        }

        count = (int)(steps + EPS) + 1;
        table(xmin, xmax, dx, count, func);
        plot(xmin, xmax, func);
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
    else if (x < 1)
        return sqrt(1 + x / (1 + x));
    else
        return 2 * fabs(sin(3 * x));
}

int check_x(double x, double (*func)(double))
{
    if (!(x >= -MAX_X && x <= MAX_X))
        return 0;


    if (func == Y && fabs(cos(x)) < EPS)
        return 0;

    return 1;
}


int input_number(const char* message, double* number)
{
    int result, ch, correct;

    while (1)
    {
        printf("%s", message);
        result = scanf("%lf", number);
        if (result == EOF)
            return 0;

        correct = (result == 1);

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            if (ch != ' ' && ch != '\t' && ch != '\r')
                correct = 0;
        }

        if (correct && *number >= -MAX_X && *number <= MAX_X)
            return 1;

        printf("Ошибка ввода. Введите число от -%.0f до %.0f.\n", MAX_X, MAX_X);
        if (ch == EOF)
            return 0;
    }
}


void table(double xmin, double xmax, double dx, int count, double (*func)(double))
{
    double x, y;
    int i;

    printf("\nТаблица значений функции\n");
    printf("--------------------+--------------------\n");
    if (func == Y)
        printf("%19s | %19s\n", "x", "Y(x)");
    else
        printf("%19s | %19s\n", "x", "V(x)");
    printf("--------------------+--------------------\n");

    for (i = 0; i < count; i++)
    {
        x = xmin + i * dx;
        if (x > xmax)
            x = xmax;

        if (check_x(x, func))
        {
            y = func(x);
            printf("%19.15g | %19.6f\n", x, y);
        }
        else
            printf("%19.15g | %19s\n", x, "---");
    }

    printf("--------------------+--------------------\n");
    printf("--- значение не определено или вне принятой точности.\n");
}


void plot(double xmin, double xmax, double (*func)(double))
{
    char screen[SCREENH][SCREENW];
    double x, y, ymin = 0, ymax = 0, hx, hy;
    int i, j, xz = -1, yz, row, points = 0;


    hx = (xmax - xmin) / (SCREENW - 1);


    for (i = 0; i < SCREENW; i++)
    {
        x = xmin + i * hx;
        if (i == SCREENW - 1)
            x = xmax;
        if (check_x(x, func))
        {
            y = func(x);
            if (y < ymin)
                ymin = y;
            if (y > ymax)
                ymax = y;
            points++;
        }
    }

    if (points == 0)
    {
        printf("\nНевозможно построить график: нет допустимых точек.\n");
        return;
    }

    if (ymin == ymax)
    {
        ymin = -1;
        ymax = 1;
    }

    hy = (ymax - ymin) / (SCREENH - 1);
    yz = (int)(ymax / hy + 0.5);
    if (xmin <= 0 && xmax >= 0)
        xz = (int)((0 - xmin) / hx + 0.5);

    for (i = 0; i < SCREENH; i++)
    {
        for (j = 0; j < SCREENW; j++)
        {
            if (i == yz && j == xz)
                screen[i][j] = '+';
            else if (i == yz)
                screen[i][j] = '-';
            else if (j == xz)
                screen[i][j] = '|';
            else
                screen[i][j] = ' ';
        }
    }

    for (i = 0; i < SCREENW; i++)
    {
        x = xmin + i * hx;
        if (i == SCREENW - 1)
            x = xmax;
        if (check_x(x, func))
        {
            y = func(x);
            row = (int)((ymax - y) / hy + 0.5);
            if (row >= 0 && row < SCREENH)
                screen[row][i] = '*';
        }
    }

    if (func == Y)
        printf("\nГрафик Y(x):\n");
    else
        printf("\nГрафик V(x):\n");

    for (i = 0; i < SCREENH; i++)
    {
        printf("%12.5g  ", ymax - i * hy);
        for (j = 0; j < SCREENW; j++)
            printf("%c", screen[i][j]);
        printf("\n");
    }

    printf("x: слева %.10g, справа %.10g\n", xmin, xmax);
    printf("* - точка графика\n");
}
