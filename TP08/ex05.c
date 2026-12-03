void ft_rev_int_tab(int *tab, int size)
{
    if (size <= 0)
        return;

    int temp[size];

    for (int i = 0; i < size; i++)
        temp[i] = tab[i];

    for (int i = 0; i < size; i++)
    {
        tab[size - 1 - i] = temp[i];
    }
}
