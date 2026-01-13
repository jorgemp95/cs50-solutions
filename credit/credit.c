#include <cs50.h>
#include <stdio.h>

#define AMEX_1 34
#define AMEX_2 37
#define MASTERCARD_LOW 51
#define MASTERCARD_HIGH 55
#define VISA_LOW 40
#define VISA_HIGH 49
#define AMEX_LENGTH 15
#define MASTERCARD_LENGTH 16
#define VISA_LENGTH_1 13
#define VISA_LENGTH_2 16

int check_credit_number(long);
int check_credit_issuer(long);
int get_first_two(long);
int get_card_length(long);

int main(void)
{
    long credit_number;
    credit_number = get_long("Number: ");
    int valid = 0;

    int issuer = check_credit_issuer(credit_number);
    if (issuer)
    {
        valid = check_credit_number(credit_number);
        if (valid)
        {
            switch (issuer)
            {
                case 1:
                    printf("AMEX\n");
                    break;
                case 2:
                    printf("MASTERCARD\n");
                    break;
                case 3:
                    printf("VISA\n");
                    break;
            }
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else
    {
        printf("INVALID\n");
    }
}

// It verifies whether the credit card number is valid as per Luhn's Algorithm. Returns 1 if valid
// or 0 if not valid.
int check_credit_number(long lng)
{
    int first_sum = 0;
    int second_sum = 0;
    int last_dig;
    int double_last_dig;
    int ret_value = 1;
    while (lng >= 10)
    {
        // We store the last digit in second_sum
        last_dig = lng % 10;
        second_sum += last_dig;

        lng = lng / 10;

        double_last_dig = (lng % 10) * 2;

        // If the product has more than one digit, we must add the sum
        // of both digits instead to first_sum
        if (double_last_dig > 9)
        {
            first_sum = first_sum + 1 + (double_last_dig % 10);
        }
        else
        {
            first_sum += double_last_dig;
        }

        // We remove the last digit to start each loop two digits away
        lng = lng / 10;
    }

    // We add the last digit in case the loop finished witha number other than 0
    first_sum += lng;

    // We check the last digit of the sum of first_sum and second_sum
    int def_dig = (first_sum + second_sum) % 10;

    if (def_dig != 0)
    {
        ret_value = 0;
    }

    return ret_value;
}

// It verifies whether the number corresponds to a valid card issuer. Returns 0 if not valid.
int check_credit_issuer(long lng)
{
    int len = get_card_length(lng);
    int digits = get_first_two(lng);
    if (len == AMEX_LENGTH && (digits == AMEX_1 || digits == AMEX_2))
    {
        return 1;
    }
    else if (len == MASTERCARD_LENGTH && (digits >= MASTERCARD_LOW && digits <= MASTERCARD_HIGH))
    {
        return 2;
    }
    else if ((len == VISA_LENGTH_1 || len == VISA_LENGTH_2) &&
             (digits >= VISA_LOW && digits <= VISA_HIGH))
    {
        return 3;
    }
    else
    {
        return 0;
    }
}

// Gets first two digits of a long integer
int get_first_two(long lng)
{
    while (lng > 99)
    {
        lng = lng / 10;
    }
    return lng;
}

// Gets number of digits of a long integer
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
