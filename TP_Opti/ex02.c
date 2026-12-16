int ft_super_sqrt(int number)
{
    int sqrt_root = -1;
    for (long i = 0; i * i <= number; i++)
    {
        if (i * i == number)
            sqrt_root = i;
    }

    return sqrt_root;
}
