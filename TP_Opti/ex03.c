int ft_super_is_prime(int number)
{
    if (number <= 1)
        return 0;

    for (int i = 2; i <= number / i; i++)
    {
        if (!(number % i))
            return 0;
    }
    return 1;
}
