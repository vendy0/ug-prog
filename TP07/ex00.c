int ft_strlen(char *str)
{
    int result = 0;

    while (str[result] != '\0')
        result++;
    return result;
}
