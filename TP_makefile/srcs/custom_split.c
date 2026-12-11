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

    if (!str || !charset)
        return 0;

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
void ft_copy(char **split_table, char *str, int index, int len, int group_index)
{
    int i = 0;

    split_table[group_index] = malloc((len + 1) * sizeof(char));
    if (!split_table[group_index])
        return;
    while (i < len)
        split_table[group_index][i++] = str[index++];
    split_table[group_index][i] = '\0';
}

void ft_find_copy(char **split_table, char *str, char *charset)
{
    int index = 0, len = 0, group_index = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!is_separator(str[i], charset))
        {
            if (len == 0)
                index = i;
            len++;
        }
        else if (len != 0)
        {
            ft_copy(split_table, str, index, len, group_index++);
            len = 0;
        }
    }
    if (len != 0) // dernier mot
        ft_copy(split_table, str, index, len, group_index++);
    split_table[group_index] = NULL; // fin du tableau
}

char **custom_split(char *str, char *charset)
{
    if (!str || !charset)
        return NULL;

    char **split_table =
        malloc((counter(str, charset) + 1) * sizeof(*split_table));
    if (!split_table)
        return NULL;
    ft_find_copy(split_table, str, charset);
    return split_table;
}

int main(void)
{
    char *str = "Bonjour M. Naider";
    char *charset = " ";
    char **res = custom_split(str, charset);

    if (!res)
        return 1;
    for (int i = 0; res[i] != NULL; i++)
    {
        printf("%s\n", res[i]);
        free(res[i]);
    }
    free(res);
    return 0;
}