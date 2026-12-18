#include <unistd.h>

void print_bits(unsigned char octet)
{
    int bit;
    char c;

    bit = 7;
    while (bit >= 0)
    {
        c = '0' + ((octet >> bit) & 1);
        write(1, &c, 1);
        bit--;
    }
}

// int main(void)
// {
//     print_bits(2);
//     return (0);
// }