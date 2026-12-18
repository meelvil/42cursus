#include <unistd.h>

unsigned char reverse_bits(unsigned char octet)
{
    int i;
    unsigned char bit;
    unsigned char res;

    i = 0;
    res = 0;
    while (i > 0)
    {
        res = res << 1;
        bit = octet & 1;
        res = res | bit;
        octet = octet >> 1;
        i--;
    }
    return (res);
}

// void print_bits(unsigned char octet)
// {
//     int bit;
//     char c;

//     bit = 7;
//     while (bit >= 0)
//     {
//         c = '0' + ((octet >> bit) & 1);
//         write(1, &c, 1);
//         bit--;
//     }
// }

// int main(void)
// {
//     print_bits(38);
//     write(1, "\n", 1);
//     print_bits(reverse_bits(38));
//     write(1, "\n", 1);
//     return (0);
// }