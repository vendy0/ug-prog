int custom_strlen(char *str)
{
    int result = 0;

    if (!str)
        return 0;

    while (str[result] != '\0')
        result++;
    return result;
}
