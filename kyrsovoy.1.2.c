// 5 ВАРИАНТ ВОЙТЕНКО АРТЁМ
// Подзадача 2 (включает подзадачу 1)

#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define MY_EPSILON 0.000000001
#define MAX_N 200 // наибольший размер массива

double calculate_Y(double x);
double calculate_V(double x);
double calculate(double (*f)(double), double x);
int graph_position(double y, double ymin, double ymax);
double* make_x(double xmin, double dx, int n);
double* calc_values(double (*func)(double), double* x, int n);
double* tabl_func(double (*func)(double), double xmin, double xmax, double dx, int* n);
double* sort_func(double* x, int n, char c);
int remove_undefined(double* y, int n);

int main()
{
    int choice, action, type, i, j, n, k, count, pos, mode, sort_choice;
    int left_open, right_open;
    double a, b, h, x, y, ymin, ymax;
    double* args;   // массив аргументов
    double* values; // массив значений функции
    double (*f)(double); // указатель на выбранную функцию (Y или V)

    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned)time(NULL));

    while (1)
    {
        puts("---- МЕНЮ ----");
        puts("0. Выход");
        puts("1. Y(x) в одной точке");
        puts("2. V(x) в одной точке");
        puts("3. Таблица Y(x)");
        puts("4. Таблица V(x)");
        puts("5. График Y(x)");
        puts("6. График V(x)");
        puts("7. Массив значений Y(x)");
        puts("8. Массив значений V(x)");
        printf("Ваш выбор: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода!\n\n");
            while (getchar() != '\n');
            continue;
        }
        if (choice == 0)
        {
            break;
        }
        if (choice < 1 || choice > 8)
        {
            printf("Неверный выбор! Попробуйте снова.\n\n");
            continue;
        }

        // нечётные пункты - функция Y, чётные - функция V
        if (choice % 2 == 1)
        {
            f = calculate_Y;
        }
        else
        {
            f = calculate_V;
        }
        // action: 1 - точка, 2 - таблица, 3 - график, 4 - массив
        action = (choice + 1) / 2;

        // ---- одна точка ----
        if (action == 1)
        {
            printf("Введите x: ");
            if (scanf("%lf", &x) != 1)
            {
                printf("Ошибка ввода!\n\n");
                while (getchar() != '\n');
                continue;
            }
            y = calculate(f, x);
            if (isnan(y))
            {
                printf(" %14.4lf | Не определено\n\n", x);
            }
            else
            {
                printf(" %14.4lf | %20.10lf\n\n", x, y);
            }
            continue;
        }

        // ---- массив значений (подзадача 2) ----
        if (action == 4)
        {
            puts("1 - значения на промежутке с шагом dx");
            puts("2 - ввести аргументы вручную");
            puts("3 - десять аргументов по xmin и dx");
            puts("4 - N случайных аргументов на промежутке");
            printf("Способ: ");
            if (scanf("%d", &mode) != 1)
            {
                printf("Ошибка ввода!\n\n");
                while (getchar() != '\n');
                continue;
            }
            if (mode == 1)
            {
                printf("Введите xmin: ");
                if (scanf("%lf", &a) != 1)
                {
                    printf("Ошибка ввода!\n\n");
                    while (getchar() != '\n');
                    continue;
                }
                printf("Введите xmax: ");
                if (scanf("%lf", &b) != 1)
                {
                    printf("Ошибка ввода!\n\n");
                    while (getchar() != '\n');
                    continue;
                }
                printf("Введите dx: ");
                if (scanf("%lf", &h) != 1)
                {
                    printf("Ошибка ввода!\n\n");
                    while (getchar() != '\n');
                    continue;
                }
                if (h <= 0 || a >= b || (b - a) / h >= MAX_N)
                {
                    printf("Ошибка: dx больше нуля, xmin меньше xmax, точек меньше 200!\n\n");
                    continue;
                }
                values = tabl_func(f, a, b, h, &n);
                args = make_x(a, h, n);
            }
            else if (mode == 2)
            {
                printf("Сколько аргументов: ");
                if (scanf("%d", &n) != 1)
                {
                    printf("Ошибка ввода!\n\n");
                    while (getchar() != '\n');
                    continue;
                }
                if (n < 1 || n > MAX_N)
                {
                    printf("Неверное количество аргументов!\n\n");
                    continue;
                }
                args = (double*)malloc(n * sizeof(double));
                for (i = 0; i < n; i++)
                {
                    printf("x[%d] = ", i + 1);
                    if (scanf("%lf", &args[i]) != 1)
                    {
                        break;
                    }
                }
                if (i < n)
                {
                    printf("Ошибка ввода!\n\n");
                    while (getchar() != '\n');
                    free(args);
                    continue;
                }
                values = calc_values(f, args, n);
            }
            else if (mode == 3)
            {
                printf("Введите xmin: ");
                if (scanf("%lf", &a) != 1)
                {
                    printf("Ошибка ввода!\n\n");
                    while (getchar() != '\n');
                    continue;
                }
                printf("Введите dx: ");
                if (scanf("%lf", &h) != 1)
                {
                    printf("Ошибка ввода!\n\n");
                    while (getchar() != '\n');
                    continue;
                }
                n = 10;
                args = make_x(a, h, n);
                values = calc_values(f, args, n);
            }
            else if (mode == 4)
            {
                printf("Введите N: ");
                if (scanf("%d", &n) != 1)
                {
                    printf("Ошибка ввода!\n\n");
                    while (getchar() != '\n');
                    continue;
                }
                printf("Начало промежутка: ");
                if (scanf("%lf", &a) != 1)
                {
                    printf("Ошибка ввода!\n\n");
                    while (getchar() != '\n');
                    continue;
                }
                printf("Конец промежутка: ");
                if (scanf("%lf", &b) != 1)
                {
                    printf("Ошибка ввода!\n\n");
                    while (getchar() != '\n');
                    continue;
                }
                if (n < 1 || n > MAX_N || a >= b)
                {
                    printf("Неверные данные!\n\n");
                    continue;
                }
                args = (double*)malloc(n * sizeof(double));
                for (i = 0; i < n; i++)
                {
                    args[i] = a + (double)rand() / RAND_MAX * (b - a);
                }
                values = calc_values(f, args, n);
            }
            else
            {
                printf("Неверный способ!\n\n");
                continue;
            }

            // таблица: аргумент и значение
            puts("\n------------------------------------------");
            if (f == calculate_Y)
            {
                puts("          ТАБЛИЦА ЗНАЧЕНИЙ Y(x)");
            }
            else
            {
                puts("          ТАБЛИЦА ЗНАЧЕНИЙ V(x)");
            }
            puts("------------------------------------------");
            puts("              X | F(X)");
            puts("------------------------------------------");
            for (i = 0; i < n; i++)
            {
                if (isnan(values[i]))
                {
                    printf(" %14.4lf | Не определено\n", args[i]);
                }
                else
                {
                    printf(" %14.4lf | %20.10lf\n", args[i], values[i]);
                }
            }
            puts("------------------------------------------");

            // сортировка вычисленных значений
            printf("Сортировать значения? (0 - нет, 1 - по возрастанию, 2 - по убыванию): ");
            if (scanf("%d", &sort_choice) != 1)
            {
                sort_choice = 0;
                while (getchar() != '\n');
            }
            if (sort_choice == 1 || sort_choice == 2)
            {
                k = remove_undefined(values, n);
                if (sort_choice == 1)
                {
                    sort_func(values, k, 'a');
                }
                else
                {
                    sort_func(values, k, 'd');
                }
                puts("Значения после сортировки (без неопределённых):");
                for (i = 0; i < k; i++)
                {
                    printf(" %20.10lf\n", values[i]);
                }
            }
            puts("");
            free(args);
            free(values);
            continue;
        }

        // ---- тип промежутка (только для таблицы) ----
        type = 1;
        if (action == 2)
        {
            puts("1 - отрезок [a, b]");
            puts("2 - интервал (a, b)");
            puts("3 - полуинтервал [a, b)");
            puts("4 - полуинтервал (a, b]");
            printf("Тип промежутка: ");
            if (scanf("%d", &type) != 1 || type < 1 || type > 4)
            {
                printf("Неверный тип промежутка!\n\n");
                while (getchar() != '\n');
                continue;
            }
        }

        // ---- ввод начала, конца и шага ----
        printf("Введите начало: ");
        if (scanf("%lf", &a) != 1)
        {
            printf("Ошибка ввода!\n\n");
            while (getchar() != '\n');
            continue;
        }
        printf("Введите конец: ");
        if (scanf("%lf", &b) != 1)
        {
            printf("Ошибка ввода!\n\n");
            while (getchar() != '\n');
            continue;
        }
        printf("Введите шаг: ");
        if (scanf("%lf", &h) != 1)
        {
            printf("Ошибка ввода!\n\n");
            while (getchar() != '\n');
            continue;
        }
        if (h <= 0 || a >= b || (b - a) / h >= 200)
        {
            printf("Ошибка: шаг больше нуля, начало меньше конца, точек меньше 200!\n\n");
            continue;
        }

        // ---- таблица ----
        if (action == 2)
        {
            left_open = (type == 2 || type == 4);
            right_open = (type == 2 || type == 3);

            puts("\n------------------------------------------");
            if (f == calculate_Y)
            {
                puts("          ТАБЛИЦА ЗНАЧЕНИЙ Y(x)");
            }
            else
            {
                puts("          ТАБЛИЦА ЗНАЧЕНИЙ V(x)");
            }
            puts("------------------------------------------");
            puts("              X | F(X)");
            puts("------------------------------------------");
            // если левый конец не входит, начинаем со второй точки
            for (i = left_open; ; i++)
            {
                x = a + i * h;
                if (x > b + MY_EPSILON)
                {
                    break;
                }
                if (right_open && fabs(x - b) < MY_EPSILON)
                {
                    break;
                }
                y = calculate(f, x);
                if (isnan(y))
                {
                    printf(" %14.4lf | Не определено\n", x);
                }
                else
                {
                    printf(" %14.4lf | %20.10lf\n", x, y);
                }
            }
            puts("------------------------------------------\n");
        }

        // ---- график (по горизонтали значение функции, по вертикали x) ----
        else
        {
            n = (int)((b - a) / h + MY_EPSILON);
            count = 0;
            ymin = 0;
            ymax = 0;
            // сначала ищем наименьшее и наибольшее значение
            for (i = 0; i <= n; i++)
            {
                y = calculate(f, a + i * h);
                if (isnan(y))
                {
                    continue;
                }
                if (count == 0 || y < ymin)
                {
                    ymin = y;
                }
                if (count == 0 || y > ymax)
                {
                    ymax = y;
                }
                count++;
            }
            if (count == 0)
            {
                printf("Нет точек для построения графика.\n\n");
                continue;
            }
            // потом печатаем точки
            puts("\n--- ГРАФИК ФУНКЦИИ ---");
            for (i = 0; i <= n; i++)
            {
                x = a + i * h;
                y = calculate(f, x);
                printf("%10.4lf | ", x);
                if (isnan(y))
                {
                    puts("Вне ОДЗ");
                    continue;
                }
                pos = graph_position(y, ymin, ymax);
                for (j = 0; j < pos; j++)
                {
                    printf(" ");
                }
                puts("*");
            }
            puts("");
        }
    }
    puts("Программа завершена.");
    return 0;
}

// Функция Y. Если x не входит в область определения, возвращает NAN
double calculate_Y(double x)
{
    double denominator;
    if (x <= 0)
    {
        return NAN;
    }
    denominator = tan(exp(cos(sqrt(x))));
    if (fabs(denominator) < MY_EPSILON)
    {
        return NAN;
    }
    return sin(x * x + 1.0 / x + pow(x, 1.0 / 3.0)) / denominator * 0.000001;
}

// Функция V. Если x не входит в область определения, возвращает NAN
double calculate_V(double x)
{
    if (x > 2.5)
    {
        return sin(2.3 * x - 1);
    }
    if (x >= 0)
    {
        if (fabs(1 - x) < MY_EPSILON)
        {
            return NAN;
        }
        return 1 - 3 * log(fabs(1 - x));
    }
    return 2 - x;
}

// Общая функция расчёта: вызывает выбранную функцию через указатель
double calculate(double (*f)(double), double x)
{
    return f(x);
}

// Для графика: на какой позиции (0..39) рисовать звёздочку
int graph_position(double y, double ymin, double ymax)
{
    if (ymax - ymin < MY_EPSILON)
    {
        return 0;
    }
    return (int)((y - ymin) / (ymax - ymin) * 39);
}

// Создаёт массив аргументов: xmin, xmin + dx, xmin + 2dx, ...
double* make_x(double xmin, double dx, int n)
{
    int i;
    double* x = (double*)malloc(n * sizeof(double));
    for (i = 0; i < n; i++)
    {
        x[i] = xmin + i * dx;
    }
    return x;
}

// Считает значения функции для каждого аргумента из массива x
double* calc_values(double (*func)(double), double* x, int n)
{
    int i;
    double* y = (double*)malloc(n * sizeof(double));
    for (i = 0; i < n; i++)
    {
        y[i] = calculate(func, x[i]);
    }
    return y;
}

// Возвращает массив значений функции на [xmin, xmax] с шагом dx
// В n записывается количество значений
double* tabl_func(double (*func)(double), double xmin, double xmax, double dx, int* n)
{
    double* x;
    double* y;
    *n = (int)((xmax - xmin) / dx + MY_EPSILON) + 1;
    x = make_x(xmin, dx, *n);
    y = calc_values(func, x, *n);
    free(x);
    return y;
}

// Сортировка пузырьком. c = 'a' - по возрастанию, c = 'd' - по убыванию
double* sort_func(double* x, int n, char c)
{
    int i, j;
    double temp;
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if ((c == 'a' && x[j] > x[j + 1]) || (c == 'd' && x[j] < x[j + 1]))
            {
                temp = x[j];
                x[j] = x[j + 1];
                x[j + 1] = temp;
            }
        }
    }
    return x;
}

// Убирает из массива значения "не определено", возвращает новый размер
int remove_undefined(double* y, int n)
{
    int i;
    int k = 0;
    for (i = 0; i < n; i++)
    {
        if (!isnan(y[i]))
        {
            y[k] = y[i];
            k++;
        }
    }
    return k;
}
