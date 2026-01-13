#include <cs50.h>
#include <stdio.h>

int get_card_length(long lng);

int main(void)
{
    long x = 1537423684;
    printf("%i\n",get_card_length(x));
}

int get_card_length(long lng)
{
    int len = 0;
    while (lng != 0)
    {
        lng = lng / 10;
        len++;
    }
    return len;
}
