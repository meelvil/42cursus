#include <unistd.h>

unsigned char swap_bits(unsigned char octet)
{
    unsigned char l_to_r;
    unsigned char r_to_l;

    l_to_r = octet >> 4;
    r_to_l = octet << 4;
    return (l_to_r | r_to_l);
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
//     print_bits(65);
//     write(1, "\n", 1);
//     print_bits(swap_bits(65));
//     write(1, "\n", 1);
//     print_bits(0xF0);
//     write(1, "\n", 1);
//     print_bits(swap_bits(0xF0));
//     write(1, "\n", 1);
//     return (0);
// }