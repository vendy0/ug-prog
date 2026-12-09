// #include <stdio.h>

// void ft_print_int_tab(int tab[], int size)
// {
//     if (size <= 0)
//         return;

//     for (int i = 0; i < size; i++)
//     {
//         printf("%d", tab[i]);
//         if (i == size - 1)
//             printf("\n");
//         else
//             printf(" ");
//     }
// }

// int ft_strlen(char *str)
// {
//     int result = 0;

//     if (!str)
//         return 0;

//     while (str[result] != '\0')
//         result++;
//     return result;
// }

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

// int count_groups(char *str, char *charset)
// {
//     int count = 0;
//     int in_group = 0;
//     int index = 0;
//     char temp = '\0';

//     for (int i = 0; str[i] != '\0'; i++)
//     {
//         if (in_group == 0)
//             index = i;

//         if (!is_separator(str[i], charset) &&
//             (is_separator(temp, charset) || index == 0))
//             in_group = 1;

//         else if (is_separator(str[i], charset) && in_group)
//         {
//             count++;
//             in_group = 0;
//             index = 0;
//         }

//         temp = str[i];
//     }
//     return count;
// }

// char **custom_split(char *str, char *charset)
// {
//     int group_number = 0;
//     int number_of_group = 0;
//     int index = 0;
//     for (int i = 0; str[i] != '\0'; i++)
//     {
//         if (group_number == 0)
//             index = i;

//         if (!is_separator(str[i], charset) && group_number > 0)
//         {

//             group_number++;
//         }
//         else if ((is_separator || index == 0) && group_number > 0)
//         {
//             split(str, index, group_number);
//             group_number = 0;
//             index = 0;
//         }
//     }
// }

// int main(void)
// {

//     return 0;
// }

#include <stdio.h>

int count_groups(char *str, char *charset)
{
    int count = 1;
    int in_group = 0;
    int index = 0;
    char temp = '\0';

    if (!str || str[0] == '\0')
        return 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!in_group)
            index = i;

        if (!is_separator(str[i], charset) &&
            (is_separator(temp, charset) || index == 0))
            in_group = 1;

        if (is_separator(str[i], charset) && in_group)
        {
            count++;
            in_group = 0;
            index = 0;
        }

        temp = str[i];
    }
    return count;
}

int main(int argc, char *argv[])
{
    argc = !argc;
    printf("%d\n", count_groups(argv[1], argv[2]));
    return 0;
}
