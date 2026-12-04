int ft_strlen(char *str)
{
    int result = 0;

    if (!str)
        return 0;

    while (str[result] != '\0')
        result++;
    return result;
}

int ft_strstr(char *src, char *search)
{
    int index_src;
    int size_src = ft_strlen(src);
    int size_search = ft_strlen(search);

    for (int i = 0; i < size_src; i++)
    {
        index_src = i;
        for (int j = 0; j <= size_search; j++)
        {
            if (search[j] != '\0' && src[index_src++] != search[j])
                break;
            else if (search[j] == '\0')
                return 1;
        }
    }
    return 0;
}
