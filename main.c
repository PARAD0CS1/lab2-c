#include <math.h>
#include <stdarg.h>
#include <stdlib.h>

#ifdef LAB2_CONSOLE
#include <stdio.h>
#endif

#define COUNT 10

int numbers[COUNT];
int memory[2 * COUNT];
int *first = memory;
int *second = memory + COUNT;

volatile double result_args;
volatile double result_array;
volatile double result_expression;
volatile int second_before;
volatile int second_after_index;
volatile int second_after_pointer;

/* 1. An average from a variable number of int arguments. */
double average_args(int count, ...)
{
    va_list args;
    int i;
    double sum = 0;

    va_start(args, count);
    for (i = 0; i < count; i++)
    {
        sum = sum + va_arg(args, int);
    }
    va_end(args);

    return sum / count;
}

/* 2. An average from the address of the first element. */
double average_array(const int *array, int count)
{
    int i;
    double sum = 0;

    for (i = 0; i < count; i++)
    {
        sum = sum + *(array + i);
    }

    return sum / count;
}

/* 3. Lab 1 (basic track), variant 7. */
double formula(double x, double y, double z)
{
    double numerator = sqrt(x + y) * log(z);
    double denominator = log10(y) + sqrt(x);

    return numerator / denominator + log(x);
}

double calculate(double (*expression)(double, double, double),
                 double x, double y, double z)
{
    return expression(x, y, z);
}

/* 4. Two logical sections of the same array of 20 elements. */
void demonstrate_boundary(void)
{
    int i;
    int element = 3;
    int offset = COUNT + element;

    for (i = 0; i < COUNT; i++)
    {
        first[i] = rand() % 100;
        second[i] = rand() % 100;
    }

    second_before = second[element];

    /* Index 13 is outside the first section and inside memory. */
    memory[offset] = 999;
    second_after_index = second[element];

    /* The same element accessed using a pointer. */
    *(memory + offset) = 777;
    second_after_pointer = second[element];
}

int main(void)
{
    int i;

    /* A fixed seed makes repeated runs in one toolchain reproducible. */
    srand(1);
    for (i = 0; i < COUNT; i++)
    {
        numbers[i] = rand() % 100;
    }

    result_args = average_args(COUNT, numbers[0], numbers[1], numbers[2],
                               numbers[3], numbers[4], numbers[5],
                               numbers[6], numbers[7], numbers[8], numbers[9]);
    result_array = average_array(numbers, COUNT);
    result_expression = calculate(formula, 4.0, 5.0, 2.0);
    demonstrate_boundary();

#ifdef LAB2_CONSOLE
    printf("Numbers:");
    for (i = 0; i < COUNT; i++)
    {
        printf(" %d", numbers[i]);
    }
    printf("\n1. Average via arguments: %.2f\n", result_args);
    printf("2. Average via pointer:   %.2f\n", result_array);
    printf("3. Variant 7 (4, 5, 2):   %.6f\n", result_expression);
    printf("4. second[3]: %d -> %d -> %d\n", second_before,
           second_after_index, second_after_pointer);
    return 0;
#else
    /* Stop here to inspect the results in Watch. */
    while (1)
    {
    }
#endif
}
