// #include <stdio.h>

int ft_super_power(int number, int power)
{
    int half;

    if (power < 0)
        return 0;
    if (power == 0 || number == 1)
        return 1;
    if (power % 2 == 0)
    {
        half = ft_super_power(number, power / 2);
        return half * half;
    }
    return number * ft_super_power(number, power - 1);
}

/*
int main(void)
{
    printf("%d\n", ft_super_power(2, 5));
    return 0;
} */
