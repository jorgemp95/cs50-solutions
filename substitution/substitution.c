// Receive a string, cyphers it by means of a Caesar's algorithm, and returns the output.

#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int check_arg(int, string[]);
string cypher(string, string);

int main(int argc, string argv[])
{
    int err = check_arg(argc, argv);

    // We proceed with the program only if there are no arg errors.
    if (err == 0)
    {
        string key = argv[1];

        // We convert the key to upper case
        for (int i = 0, n = strlen(key); i < n; i++)
        {
            key[i] = toupper(key[i]);
        }

        string input = get_string("plaintext:");
        string output = cypher(input, key);

        printf("ciphertext: %s\n", output);
    }

    return err;
}

int check_arg(int argc, string argv[])
{
    int check_string(string);

    // Checks that there is only one argument.
    if (argc != 2)
    {
        printf("Expected one arg. You introduced %i args.\n", argc - 1);
        return 1;
    }

    // Checks that the argument is 26-char long
    else if (strlen(argv[1]) != 26)
    {
        printf("Expected a 26-char key.\n");
        return 1;
    }

    // Checks that all char are unique
    else if (check_string(argv[1]))
    {
        printf("String must be unique.\n");
        return 1;
    }
    else
    {
        return 0;
    }
}

// Cyphers through Caesar's algorithm a string s with the key key.
string cypher(string s, string key)
{
    int len = strlen(s);

    // This variable registers whether a conversion lower to upper has been made
    bool f_lower = false;
    for (int i = 0; i < len; i++)
    {
        if (isalpha(s[i]))
        {
            if (islower(s[i]))
            {
                f_lower = true;
                s[i] = toupper(s[i]);
            }

            // We convert only upper caps
            s[i] = key[s[i] - 'A'];

            // Reversing case transformation
            if (f_lower)
            {
                f_lower = false;
                s[i] = tolower(s[i]);
            }
        }
    }

    return s;
}

// Checks whether the string s has repeated characters and whether they're all alphabetic
int check_string(string s)
{
    int len = strlen(s);

    // We convert the key to upper case
    for (int i = 0; i < len; i++)
    {
        s[i] = toupper(s[i]);
    }

    char check[len];
    for (int i = 0; i < len; i++)
    {
        check[i] = '0';
    }

    for (int i = 0; i < len; i++)
    {
        if (!isalpha(s[i]))
        {
            return 1;
        }
        else
        {
            for (int j = 0; j < len; j++)
            {
                if (s[i] == check[j])
                {
                    return 1;
                }
            }
            check[i] = s[i];
        }
    }
    return 0;
}
