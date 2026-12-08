#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>

#define MAX_SIZE 1000

int delete_elements(double* x, int size, int n, int k)
{
    int i;
    for (i = k; i < size; i++)
        x[i - (k - n + 1)] = x[i];
    return size - (k - n + 1);
}

int main()
{
    double x[MAX_SIZE];
    int size, n, k, i, choice;
    FILE* input = stdin, * file;

    setlocale(LC_ALL, "ru_RU.UTF-8");
    setlocale(LC_NUMERIC, "C");
    printf("1 - Ввод с клавиатуры, 2 - Чтение из файла: ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2))
        return 1;
    if (choice == 2)
        input = fopen("input.txt", "r");
    else
        printf("Введите размер массива и его элементы: ");
    if (input == NULL)
    {
        printf("Не удалось открыть input.txt.\n");
        return 1;
    }
    if (fscanf(input, "%d", &size) != 1 || size < 1 || size > MAX_SIZE)
        goto error;
    for (i = 0; i < size; i++)
        if (fscanf(input, "%lf", &x[i]) != 1 || !isfinite(x[i]))
            goto error;
    if (input != stdin)
        fclose(input);

    printf("Введите n и k (от 1 до %d): ", size);
    if (scanf("%d%d", &n, &k) != 2 || n < 1 || k < n || k > size)
    {
        printf("Неверные номера элементов.\n");
        return 1;
    }
    size = delete_elements(x, size, n, k);
    printf("Результат (%d элементов): ", size);
    for (i = 0; i < size; i++)
        printf("%g ", x[i]);
    printf("\n");

    file = fopen("results.txt", "w");
    if (file == NULL)
        return 1;
    fprintf(file, "%d\n", size);
    for (i = 0; i < size; i++)
        fprintf(file, "%.17g\n", x[i]);
    if (ferror(file))
    {
        fclose(file);
        return 1;
    }
    return fclose(file) != 0;

error:
    if (input != stdin)
        fclose(input);
    printf("Ошибка ввода массива.\n");
    return 1;
}
