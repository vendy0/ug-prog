char *ft_substr(char *str, int start, int length)
{
    static char dest[4096];
    int len = 0, i = 0;

    if (!str)
        return dest[0] = '\0', dest;
    while (str[len])
        len++;
    if (start < 0)
        start = 0;
    if (start >= len || length <= 0)
        length = 0;
    else if (length > len - start)
        length = len - start;
    if (length > 4095)
        length = 4095;
    while (i < length)
        dest[i] = str[start + i], i++;
    dest[i] = '\0';
    return dest;
}