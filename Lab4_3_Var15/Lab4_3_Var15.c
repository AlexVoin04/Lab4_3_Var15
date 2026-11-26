/*
 * Лабораторный практикум по языку Си, раздел 4.3:
 * «Итерационные циклы и приближенные вычисления», Вариант 15.
 *
 * Ряд: S(x) = sum_{n=1..inf} cos((2n - 1) * x) / (2n - 1)
 * Контрольная функция: F(x) = 0.5 * ln(ctg(x / 2)) = 0.5 * log(1.0 / tan(x / 2.0))
 */

#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <windows.h>

/*
 * Вычисляет сумму ряда S(x) рекуррентным способом без вызова sin()/cos() в цикле.
 * Параметры:
 *   x          - значение аргумента (в радианах);
 *   eps        - требуемая точность (мажорантная оценка 1 / (2n - 1) > eps);
 *   iterations - указатель для записи числа выполненных итераций (слагаемых n).
 */
double calc_series(double x, double eps, int *iterations)
{
    /* Предварительно вычисляем шаг угла 2x и начальные значения для n = 1 */
    const double cos2x = cos(2.0 * x);
    const double sin2x = sin(2.0 * x);

    double cos_curr = cos(x);
    double sin_curr = sin(x);

    double sum = 0.0;
    int n = 1;

    /*
     * Ряд не является монотонным, поэтому для оценки границы слагаемого
     * заменяем |cos((2n - 1)x)| на верхнюю границу 1: 1.0 / (2 * n - 1) > eps.
     */
    while ((1.0 / (2 * n - 1)) > eps)
    {
        sum += cos_curr / (2 * n - 1);

        /* Рекуррентный пересчет cos((2n + 1)x) и sin((2n + 1)x) по формулам суммы углов */
        double cos_prev = cos_curr;
        double sin_prev = sin_curr;
        cos_curr = cos_prev * cos2x - sin_prev * sin2x;
        sin_curr = sin_prev * cos2x + cos_prev * sin2x;

        n++;
    }

    if (iterations != NULL)
    {
        *iterations = n - 1;
    }

    return sum;
}

/*
 * Вычисляет значение контрольной функции F(x) = 0.5 * ln(ctg(x / 2)).
 */
double calc_control(double x)
{
    return 0.5 * log(1.0 / tan(x / 2.0));
}

int main(void)
{
    const double eps = 0.0001;
    const double x_start = 0.1;
    const double x_step = 0.1;
    const int steps_count = 9; /* x = 0.1, 0.2, ..., 0.9 */

    /* Настройка кодировки Windows-1251 для корректного отображения кириллицы в консоли */
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");

    printf("Лабораторная работа 4.3 (Вариант 15)\n");
    printf("Точность вычислений: eps = %.4lf\n", eps);
    printf("Проверка ОДЗ: на [0.1; 0.9] ряд сходится, tg(x/2) > 0, F(x) непрерывна.\n\n");

    printf("+-------+------------+------------+------------+---------------+\n");
    printf("|   x   | Итерации n |    S(x)    |    F(x)    | |S(x) - F(x)| |\n");
    printf("+-------+------------+------------+------------+---------------+\n");

    for (int i = 1; i <= steps_count; i++)
    {
        /* Целочисленный счетчик исключает накопление погрешности шага 0.1 */
        double x = x_start + (i - 1) * x_step;
        double tan_half = tan(x / 2.0);

        /* Защита от выхода за область определения контрольной функции (x = 0, pi) */
        if (x <= 0.0 || tan_half <= 0.0)
        {
            printf("| %5.1lf | Точка вне области определения контрольной функции    |\n", x);
            continue;
        }

        int n = 0;
        double series_val = calc_series(x, eps, &n);
        double control_val = calc_control(x);
        double abs_error = fabs(series_val - control_val);

        printf("| %5.1lf | %10d | %10.4lf | %10.4lf | %13.6lf |\n",
               x, n, series_val, control_val, abs_error);
    }

    printf("+-------+------------+------------+------------+---------------+\n");

    return 0;
}
