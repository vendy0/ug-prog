int ft_super_power(int number, int power)
{
    if (power == 0)
        return 1;

    int result = 0;

    for (int i = 1; i <= power; i++)
    {
        if (result == 0)
            result++;
        result *= number;
    }

    return result;
}
