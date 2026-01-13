#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int convert(string input);
int power(int, int);

int main(void)
{
    string input = get_string("Enter a positive integer: ");

    for (int i = 0, n = strlen(input); i < n; i++)
    {
        if (!isdigit(input[i]))
        {
            printf("Invalid Input!\n");
            return 1;
        }
    }

    // Convert string to int
    printf("%i\n", convert(input));
}

int convert(string input)
{
    int sum = 0;
    int number;
    for (int i = 0, n = strlen(input); i < n; i++)
    {
        number = (int) input[i] - 48;
        sum += number * power(10, n - i - 1);
    }

    return sum;
}

// Exponentiates n to the power of exp
int power(int n, int exp)
{
    if (exp == 0)
    {
        return 1;
    }
    else if (exp == 1)
    {
        return n;
    }

    return n * power(n, exp - 1);
}
