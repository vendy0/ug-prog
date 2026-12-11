#include <stdio.h>
#include <stdlib.h>

int ft_get_index(char *tab, char search)
{
    if (!tab || !search)
        return -1;

    for (int i = 0; tab[i] != '\0'; i++)
    {
        if (tab[i] == search)
            return i;
    }
    return -1;
}

int is_separator(char c, char *charset)
{
    return ft_get_index(charset, c) != -1;
}

int counter(char *str, char *charset)
{
    int is_group = 1;
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (is_separator(str[i], charset))
            is_group = 1;
        else if (is_group)
        {
            count++;
            is_group = 0;
        }
    }
    return count;
}

void ft_find_copy(char **split_table, char *str, char *charset)
{
    int is_group = 1, count = 0, len = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (is_separator(str[i], charset))
            is_group = 1;
        else if (is_group)
        {
            count++;
            is_group = 0;
        }
    }
}

void ft_copy()
{
}

char **custom_split(char *str, char *charset)
{
    char **split_table = malloc(counter(str, charset) * sizeof(split_table));
    ft_find_copy(split_table, str, charset)
}

int main(int argc, char *argv[])
{
    argc = !argc;
    printf("%d\n", count_groups(argv[1], argv[2]));
    return 0;
}
