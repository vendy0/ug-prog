// #include <stdio.h>

int ft_super_sqrt(int number)
{
    int low = 0, high = number;
    long mid, sqrt;

    if (number < 0)
        return -1;

    while (low <= high)
    {
        mid = (low + high) / 2;
        sqrt = mid * mid;

        if (sqrt == number)
            return mid;
        else if (sqrt < number)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

/* int main(void)
{
    printf("%d\n", ft_super_sqrt(2147395600));
    return 0;
} */
