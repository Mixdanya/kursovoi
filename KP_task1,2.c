#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <locale.h>

double y(double x);
double v(double x);
int odz_y(double x);
double point(double a, double h, int i);
int grid(double x[], double a, double b, double h, int type);
int arguments(double x[], int method, int n, double a, double b, double h);
int tabl_func(double (*f)(double), int has_tan, double x[], double z[], int n);
int plot(double (*f)(double), int has_tan, double a, double b);
int sort_func(double z[], int n, char order);

int main() {
	double (*func[])(double) = {y, v};
	time_t start_time;
	double x[1000] = {0}, z[1000];
	int choice, mode, size, i, has_tan;
	char order;

	setlocale(LC_CTYPE, "Russian");
	time(&start_time);
	srand((unsigned)start_time);
	printf("Михайлов Д. Р.   бИД-261   Вариант 20\n"
	       "Вычисление функций, таблицы, графики и сортировка. Углы в радианах.\n");
	while (1) {
		double a = 0, b = 0, h = 0;
		int type = 0, method = 0, n = 0;

		printf("\n1. Y(x) = tg(x) - x*cos(3x)\n"
		       "2. V(x) = (1+x)/(1+x^2)     при x < 0\n"
		       "          sqrt(1+x/(1+x))   при 0 <= x < 1\n"
		       "          2*|sin(3x)|       при x >= 1\n0. Выход\nФункция: ");
		choice = 0;
		scanf("%d", &choice);
		if (choice < 1 || choice > 2) return 0;
		has_tan = (choice == 1);
		choice--;
		printf("1. Точка   2. Таблица   3. График   4. Набор аргументов   0. Назад\n");
		mode = 0;
		scanf("%d", &mode);
		switch (mode) {
		case 1:
			printf("Введите x: ");
			scanf("%lf", &x[0]);
			n = 1;
			break;
		case 2:
			printf("Введите a, b и шаг: ");
			scanf("%lf%lf%lf", &a, &b, &h);
			printf("1. [a;b]   2. (a;b)   3. [a;b)   4. (a;b]\n");
			scanf("%d", &type);
			n = grid(x, a, b, h, type);
			break;
		case 3:
			printf("Границы графика a и b: ");
			scanf("%lf%lf", &a, &b);
			size = plot(func[choice], has_tan, a, b);
			printf("Точек на графике: %d\n", size);
			continue;
		case 4:
			printf("1. Вручную   2. Десять точек с шагом   3. Случайные точки   0. Назад\n");
			scanf("%d", &method);
			if (method == 2) {
				printf("Начальный x и шаг: ");
				scanf("%lf%lf", &a, &h);
			} else {
				if (method != 1 && method != 3) continue;
				printf("Количество от 1 до 1000: ");
				scanf("%d", &n);
				if (n < 1 || n > 1000) continue;
				if (method == 1) {
					printf("Введите аргументы: ");
					for (i = 0; i < n; i++) scanf("%lf", &x[i]);
					break;
				}
				printf("Границы a и b: ");
				scanf("%lf%lf", &a, &b);
			}
			n = arguments(x, method, n, a, b, h);
			break;
		default: continue;
		}
		if (n == 0) continue;
		size = tabl_func(func[choice], has_tan, x, z, n);
		if (mode == 1 || size == 0) continue;
		printf("+ По возрастанию   - По убыванию   0 Назад\n");
		order = '0';
		scanf(" %c", &order);
		if (order == '+' || order == '-') {
			printf("Число обменов: %d\n", sort_func(z, size, order));
			printf("Отсортированный массив:\n");
			for (i = 0; i < size; i++) printf("%.10g\n", z[i]);
		}
	}
}

double y(double x) { return tan(x) - x * cos(3 * x); }

double v(double x) {
	if (x < 0) return (1 + x) / (1 + x * x);
	else if (x < 1) return sqrt(1 + x / (1 + x));
	else return 2 * fabs(sin(3 * x));
}

int odz_y(double x) { return fabs(cos(x)) > 1e-14; }

double point(double a, double h, int i) {
	double x = a + i * h, eps = (fabs(a) + fabs(i * h)) * 5e-16;
	if (i > 0 && a != 0 && fabs(x) <= eps) return 0;
	if (i > 0 && a != 1 && fabs(x - 1) <= eps) return 1;
	return x;
}

int grid(double x[], double a, double b, double h, int type) {
	double steps;
	int i, n = 0;
	if (h <= 0 || a > b || type < 1 || type > 4) return 0;
	steps = (b - a) / h;
	if (fabs(steps - round(steps)) <= 1e-15 * steps) steps = round(steps);
	i = (type == 2 || type == 4);
	for (; i <= steps; i++) {
		if (i == steps && (type == 2 || type == 3)) break;
		if (n == 1000) return 0;
		if (i == steps) x[n] = b;
		else x[n] = point(a, h, i);
		n++;
	}
	return n;
}

int arguments(double x[], int method, int n, double a, double b, double h) {
	int i;
	if (method == 2) {
		for (i = 0; i < 10; i++) x[i] = point(a, h, i);
		return 10;
	}
	for (i = 0; i < n; i++) x[i] = a + (b - a) * (rand() % 10001) / 10000.0;
	return n;
}

int tabl_func(double (*f)(double), int has_tan, double x[], double z[], int n) {
	int i, k = 0;
	printf("\n%14s | %14s\n", "x", "f(x)");
	for (i = 0; i < n; i++) {
		printf("%14.12g | ", x[i]);
		if (has_tan && !odz_y(x[i])) printf("не определено\n");
		else {
			z[k] = f(x[i]);
			if (z[k] != 0 && fabs(z[k]) < 1e-6) printf("%14.8g\n", z[k]);
			else printf("%14.6f\n", z[k]);
			k++;
		}
	}
	return k;
}

int plot(double (*f)(double), int has_tan, double a, double b) {
	double x, z[60], low = 0, high = 0, hx, hy;
	int i, j, row[60], ox, oy = -1, count = 0;
	if (a >= b) return 0;
	hx = b / 59 - a / 59;
	for (i = 0; i < 60; i++) {
		x = point(a, hx, i);
		if (i == 59) x = b;
		row[i] = -1;
		if (has_tan && !odz_y(x)) continue;
		z[i] = f(x);
		count++;
		row[i] = 0;
		if (z[i] < low) low = z[i];
		if (z[i] > high) high = z[i];
	}
	if (low == high) high = 1;
	hy = high / 39 - low / 39;
	if (hx == 0 || hy == 0) return 0;
	ox = (int)round(high / hy);
	if (a <= 0 && b >= 0) oy = (int)round(-a / hx);
	for (i = 0; i < 60; i++)
		if (row[i] == 0) row[i] = (int)round(high / hy - z[i] / hy);
	printf("\n");
	for (j = 0; j < 40; j++) {
		for (i = 0; i < 60; i++) {
			if (row[i] == j) putchar('*');
			else if (i == oy && j == ox) putchar('+');
			else if (j == ox) putchar('-');
			else if (i == oy) putchar('|');
			else putchar(' ');
		}
		putchar('\n');
	}
	return count;
}

int sort_func(double z[], int n, char order) {
	int i, j, swaps = 0;
	double temp;
	for (i = n - 1; i > 0; i--) {
		for (j = 0; j < i; j++) {
			if ((order == '+' && z[j] > z[j + 1]) ||
			    (order == '-' && z[j] < z[j + 1])) {
				temp = z[j];
				z[j] = z[j + 1];
				z[j + 1] = temp;
				swaps++;
			}
		}
	}
	return swaps;
}
