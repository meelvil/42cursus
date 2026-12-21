#include <unistd.h>

// Write a program that takes a string and displays this string after rotating it
// one word to the left.
// Thus, the first word becomes the last, and others stay in the same order.
// A "word" is defined as a part of a string delimited either by spaces/tabs, or
// by the start/end of the string.
// Words will be separated by only one space in the output.

int is_space(char c)
{
    return (c == ' ' || c == '\t');
}

int main(int argc, char **argv)
{
    char *s;
    char *first;
    int first_len = 0;
    int i = 0;
    int start = 0;
    int printed = 0;

    if (argc == 2)
    {
        s = argv[1];
        while (is_space(s[i]))
            i++;
        first = &s[i];
        while (s[i] && !is_space(s[i]))
        {
            first_len++;
            i++;
        }
        while (s[i])
        {
            while (is_space(s[i]))
                i++;
            start = i;
            while (s[i] && !is_space(s[i]))
                i++;
            if (i > start)
            {
                write(1, &s[start], i - start);
                write(1, " ", 1);
                printed = 1;
            }
        }
        write(1, first, first_len);
        (void)printed;
    }
    write(1, "\n", 1);
    return (0);
}
