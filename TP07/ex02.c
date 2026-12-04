int ft_strlen(char *str)
{
    int result = 0;

    if (!str)
        return 0;

    while (str[result] != '\0')
        result++;
    return result;
}

void ft_str_cpy(char *src, char *dest)
{
    int size_src = ft_strlen(src);

    if (!src || !dest)
        return;

    for (int i = 0; i < size_src; i++)
    {
        if (dest[i] == '\0')
            break;
        dest[i] = src[i];
    }
}
