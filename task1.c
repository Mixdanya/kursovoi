#include <stdio.h>
#include <math.h>
#include <locale.h>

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

int odz_Y(double x)
{
    if (fabs(x) <= 1000000 && fabs(cos(x)) >= 0.00000001)
        return 1;
    else
        return 0;
}

int odz_V(double x)
{
    if (fabs(x) <= 1000000)
        return 1;
    else
        return 0;
}

int odz(int choice, double x)
{
    if (choice == 1)
        return odz_Y(x);
    else
        return odz_V(x);
}

double calculate(int choice, double x)
{
    if (choice == 1)
        return Y(x);
    else
        return V(x);
}

void print_value(int choice, double x)
{
    if (odz(choice, x))
        printf("%12.6f | %12.6f\n", x, calculate(choice, x));
    else
        printf("%12.6f | Не определено\n", x);
}

void header(int choice)
{
    if (choice == 1)
        printf("%12s | %12s\n", "x", "Y(x)");
    else
        printf("%12s | %12s\n", "x", "V(x)");
}

int make_grid(double xmin, double xmax, double dx, int type, double x[])
{
    int i, n = 0;
    double steps;

    if (dx <= 0 || xmax < xmin)
        return 0;

    steps = (xmax - xmin) / dx;
    if (steps >= 1000)
        return 0;

    if (type == 2 || type == 4)
        i = 1;
    else
        i = 0;

    while (i <= steps + 0.00000001 && n < 1000)
    {
        if ((type == 2 || type == 3) && i >= steps - 0.00000001)
            break;
        x[n] = xmin + i * dx;
        n++;
        i++;
    }
    return n;
}

void plot(int choice, double xmin, double xmax)
{
    double x, y[60], ymin = 0, ymax = 0, hx, hy;
    int i, j, points[60], xz = -1, yz;

    if (xmax <= xmin)
        return;

    hx = (xmax - xmin) / 59;
    if (hx <= 0)
        return;

    for (i = 0; i < 60; i++)
    {
        x = xmin + i * hx;
        if (odz(choice, x))
        {
            y[i] = calculate(choice, x);
            if (y[i] < ymin)
                ymin = y[i];
            if (y[i] > ymax)
                ymax = y[i];
        }
    }

    if (ymin == ymax)
    {
        ymin = -1;
        ymax = 1;
    }

    hy = (ymax - ymin) / 39;
    yz = (int)(ymax / hy + 0.5);
    if (xmin <= 0 && xmax >= 0)
        xz = (int)(-xmin / hx + 0.5);

    for (i = 0; i < 60; i++)
    {
        x = xmin + i * hx;
        if (odz(choice, x))
            points[i] = (int)((ymax - y[i]) / hy + 0.5);
        else
            points[i] = -1;
    }

    for (j = 0; j < 40; j++)
    {
        for (i = 0; i < 60; i++)
        {
            if (points[i] == j)
                printf("*");
            else if (i == xz && j == yz)
                printf("+");
            else if (j == yz)
                printf("-");
            else if (i == xz)
                printf("|");
            else
                printf(" ");
        }
        printf("\n");
    }
}

void table(int choice, double x[], int n)
{
    int i;
    header(choice);
    for (i = 0; i < n; i++)
        print_value(choice, x[i]);
}

int main(void)
{
    double x, xmin, xmax, dx, arguments[1000];
    int choice = 0, action = 0, type, n;

    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");
    printf("Курсовой проект. Вариант 20. Подзадача 1\n");

    do
    {
        printf("\n1 - Y(x)\n2 - V(x)\n0 - Выход\n");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
        case 2:
            break;
        case 0:
            return 0;
        default:
            continue;
        }

        printf("\n1 - Вычислить значение\n2 - Табулировать\n3 - Построить график\n0 - Назад\n");
        scanf("%d", &action);

        switch (action)
        {
        case 1:
            printf("Введите x: ");
            scanf("%lf", &x);
            header(choice);
            print_value(choice, x);
            break;

        case 2:
            printf("Введите xmin, xmax и шаг dx: ");
            scanf("%lf%lf%lf", &xmin, &xmax, &dx);
            printf("1 - [a;b], 2 - (a;b), 3 - [a;b), 4 - (a;b]\n");
            scanf("%d", &type);
            n = make_grid(xmin, xmax, dx, type, arguments);
            table(choice, arguments, n);
            break;

        case 3:
            printf("Введите xmin и xmax: ");
            scanf("%lf%lf", &xmin, &xmax);
            plot(choice, xmin, xmax);
            break;
        }
    } while (choice != 0);

    return 0;
}
