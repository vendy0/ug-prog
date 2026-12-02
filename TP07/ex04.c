#include <stdio.h>

void ft_print_int_tab(char tab[], int size)
{
    if (size <= 0)
        return;

    for (int i = 0; i < size; i++)
    {
        printf("%c", tab[i]);
        if (i == size - 1)
            printf("\n");
    }
}

int ft_strlen(char *str)
{
    int result = 0;

    while (str[result] != '\0')
        result++;
    return result;
}

char *ft_substr(char *str, int start, int length)
{
    char *result;
    int index = 0;

    length = length < 0 ? 0 : length;
    start = start < 0 ? 0 : start;

    for (int i = start; i < start + length; i++)
    {
        if (str[i] == '\0')
            break;
        result[index++] = str[i];
    }
    result[index] = '\0';
    return result;
}

int main(void)
{
    char src[] = "J’aime les poney";
    char *r = ft_substr(src, 11, 5);

    ft_print_int_tab(r, ft_strlen(r));

    return 0;
}