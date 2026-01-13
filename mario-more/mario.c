#include <cs50.h>
#include <stdio.h>

void generate_Mario_pyramid(int h);

// Prints a Mario pyramid of 'height' rows tall, asking the user for input, which needs to be
// between 1 and 8
int main(void)
{
    int height;
    do
    {
        height = get_int("Height: ");
    }
    while (height < 1 || height > 8);

    generate_Mario_pyramid(height);
}

// Gets height h and prints a pyramid of height h separated by a two column wide gap
void generate_Mario_pyramid(int h)
{
    for (int i = 1; i <= h; i++)
    {
        for (int j = 1; j <= h - i; j++)
        {
            printf(" ");
        }
        for (int j = 1; j <= i; j++)
        {
            printf("#");
        }
        printf("  ");
        for (int j = 1; j <= i; j++)
        {
            printf("#");
        }
        printf("\n");
    }
}
