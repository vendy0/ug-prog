void ft_str_n_cpy(char *src, char *dest, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (src[i] == '\0')
            break;
        dest[i] = src[i];
    }
}

// if dest arrive à terme