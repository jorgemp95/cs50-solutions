#include <cs50.h>
#include <stdio.h>

// Asks the user for input and prints "hello, " and the name of the user.
int main(void)
{
    string name = get_string("Enter your name: ");
    printf("hello, %s\n", name);
}
