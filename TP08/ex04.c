void ft_ultimate_div_mod(int *a, int *b)
{
    if (*b == 0 || !a || !b)
        return;
    int temp1 = *a / *b;
    int temp2 = *a % *b;

    *a = temp1;
    *b = temp2;
}
