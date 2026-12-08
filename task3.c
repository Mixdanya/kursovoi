#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

#define MAX_SIZE 1000

int delete_elements(double* x, int size, int n, int k)
{
    int i;
    int count = k - n + 1;

    for (i = k; i < size; i++)
        x[i - count] = x[i];

    return size - count;
}

int main()
{
    double x[MAX_SIZE];
    int size, n, k, i, choice;
    FILE* input = stdin;
    FILE* file;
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
        return 1;

    if (fscanf(input, "%d", &size) != 1 || size < 1 || size > MAX_SIZE)
    {
        if (input != stdin)
            fclose(input);
        return 1;
    }

    for (i = 0; i < size; i++)
    {
        if (fscanf(input, "%lf", &x[i]) != 1)
        {
            if (input != stdin)
                fclose(input);
            return 1;
        }
    }

    if (input != stdin)
        fclose(input);

    printf("Введите n и k (от 1 до %d): ", size);
    if (scanf("%d%d", &n, &k) != 2 || n < 1 || k < n || k > size)
        return 1;

    size = delete_elements(x, size, n, k);

    printf("Результат (%d элементов): ", size);
    for (i = 0; i < size; i++)
        printf("%g ", x[i]);
    printf("\n");

    file = fopen("results.txt", "w");
    if (file == NULL)
        return 1;

    if (fprintf(file, "%d\n", size) < 0)
    {
        fclose(file);
        return 1;
    }
    for (i = 0; i < size; i++)
    {
        if (fprintf(file, "%.17g\n", x[i]) < 0)
        {
            fclose(file);
            return 1;
        }
    }

    return fclose(file) != 0;
}
