#include <unistd.h>

void ft_sort_tab(char **tab, int size)
{
    int i = 0;
    int j, k;
    char *temp;

    while (i < size)
    {
        j = 0;
        while (j < size - 1 - i)
        {
            k = 0;
            while (tab[j][k] != '\0' && tab[j + 1][k] != '\0' &&
                   tab[j][k] == tab[j + 1][k])
                k++;
            if (tab[j][k] > tab[j + 1][k])
            {
                temp = tab[j];
                tab[j] = tab[j + 1];
                tab[j + 1] = temp;
            }
            j++;
        }
        i++;
    }
}

static void ft_putstr_nl(char *str)
{
    int i;

    i = 0;
    while (str[i] != '\0')
    {
        write(1, &str[i], 1);
        i++;
    }
    write(1, "\n", 1);
}

int main(int argc, char **argv)
{
    int i;

    if (argc <= 1)
        return (0);
    ft_sort_tab(argv + 1, argc - 1);
    i = 1;
    while (i < argc)
    {
        ft_putstr_nl(argv[i]);
        i++;
    }
    return (0);
}