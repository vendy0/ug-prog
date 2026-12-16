int ft_super_fibonacci(int index)
{
    int prev, curr, next, i;

    if (index < 0 || index > 46)
        return (-1);
    if (index == 0)
        return (0);
    prev = 0;
    curr = 1;
    i = 2;
    while (i <= index)
    {
        next = prev + curr;
        prev = curr;
        curr = next;
        i++;
    }
    return curr;
}
