void ft_div_mod(int a, int b, int *div, int *mod)
{
    if (b == 0 || !div || !mod)
        return;
    *div = a / b;
    *mod = a % b;
}
