#include <unistd.h>

void custom_putstr(char *str)
{
    int i = 0;

    if (!str)
        return;

    while (str[i] != '\0')
        write(1, &str[i++], 1);
}
