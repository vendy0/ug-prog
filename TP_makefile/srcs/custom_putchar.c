#include <unistd.h>

void custom_putchar(char c)
{
    write(1, &c, 1);
}
