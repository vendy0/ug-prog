#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct struct_datas
{
    char *buffer;
    long size;
    long bytes;
    char vide;
    char obstacle;
    char plein;
    long rows;
    long cols;
    long last_row_coord;
    long last_col_coord;
    long side;
    long header;
    long larger_side;
} type_datas;

void fill_square(type_datas *datas)
{
    long r = datas->last_row_coord - datas->side + 1;
    long c, index;

    while (r <= datas->last_row_coord)
    {
        c = datas->last_col_coord - datas->side + 1;
        while (c <= datas->last_col_coord)
        {
            index = datas->header + r * (datas->cols + 1) + c;
            datas->buffer[index] = datas->plein;
            c++;
        }
        r++;
    }
}

void put_nbr(int nbr)
{
    char digit;

    if (nbr >= 10)
        put_nbr(nbr / 10);
    digit = '0' + nbr % 10;
    write(1, &digit, 1);
}

int *create_table(type_datas *datas)
{
    int *table;

    table = malloc(datas->rows * datas->cols * sizeof(int));
    return table;
}

int min_of_three(int a, int b, int c)
{
    int min = a;

    if (b < min)
        min = b;
    if (c < min)
        min = c;

    return min;
}
int fillit(type_datas *datas)
{
    int *table = create_table(datas);
    long c, r = 0;
    int el, left, top, top_left;
    int header = datas->header;
    datas->side = 0;

    if (table == NULL)
        return -1;
    while (r < datas->rows)
    {
        c = 0;
        while (c < datas->cols)
        {
            if (datas->buffer[header + (datas->cols + 1) * r + c] ==
                datas->obstacle)
                el = 0;
            else if (r == 0 || c == 0)
                el = 1;
            else
            {
                left = table[datas->cols * r + (c - 1)];
                top = table[datas->cols * (r - 1) + c];
                top_left = table[datas->cols * (r - 1) + (c - 1)];
                el = min_of_three(left, top, top_left) + 1;
            }
            if (el > datas->side)
            {
                datas->side = el;
                datas->last_col_coord = c;
                datas->last_row_coord = r;
            }
            table[datas->cols * r + c] = el;
            c++;
        }
        r++;
    }

    free(table);
    fill_square(datas);
    return 0;
}

int is_digit(char character)
{
    return (character >= '0' && character <= '9');
}

long read_number(type_datas *datas, long *i)
{
    long number = 0;

    while (*i < datas->bytes && is_digit(datas->buffer[*i]))
    {
        if (number > 100000000)
            return -1;
        number = number * 10 + (datas->buffer[*i] - '0');
        *i = *i + 1;
    }
    return number;
}

long parse_header(type_datas *datas)
{
    long i = 0;
    long number = read_number(datas, &i);

    if (i == 0 || number <= 0 || i + 3 >= datas->bytes)
        return -1;
    if (datas->buffer[i + 3] != '\n')
        return -1;
    datas->vide = datas->buffer[i];
    datas->obstacle = datas->buffer[i + 1];
    datas->plein = datas->buffer[i + 2];
    datas->header = i + 4;
    datas->rows = number;

    if (datas->vide == datas->plein || datas->plein == datas->obstacle)
        return -1;
    if (datas->vide == datas->obstacle)
        return -1;

    return number;
}

long next_col(type_datas *datas, char character, long col, long rows)
{
    if (character == '\n')
    {
        if (col == 0 || (rows > 0 && col != datas->cols))
            return -1;
        datas->cols = col;
        return 0;
    }
    if (character == datas->vide || character == datas->obstacle)
        return col + 1;
    return -1;
}

long check_lines(type_datas *datas)
{
    long i = datas->header, col = 0, rows = 0;

    while (i < datas->bytes && col != -1)
    {
        col = next_col(datas, datas->buffer[i], col, rows);
        if (datas->buffer[i] == '\n')
            rows++;
        i++;
    }
    if (col != 0)
        return -1;
    return rows;
}

int ft_realloc(type_datas *datas)
{
    long i = 0;
    char *new_buffer = malloc((datas->size * 2) + 1);

    if (new_buffer == NULL)
        return -1;
    i = 0;
    while (i < datas->bytes)
    {
        new_buffer[i] = datas->buffer[i];
        i++;
    }
    free(datas->buffer);
    datas->buffer = new_buffer;
    datas->size = datas->size * 2;
    return 0;
}

long ft_read(int fd, type_datas *datas)
{
    long ret =
        read(fd, datas->buffer + datas->bytes, datas->size - datas->bytes);
    while (ret > 0)
    {
        datas->bytes = datas->bytes + ret;
        if (datas->bytes == datas->size && ft_realloc(datas) == -1)
            return -1;
        ret =
            read(fd, datas->buffer + datas->bytes, datas->size - datas->bytes);
    }
    datas->buffer[datas->bytes] = '\0';
    return ret;
}

int count_fd(int fd)
{
    type_datas datas;
    int valide = -1;
    long number;

    datas.size = 16;
    datas.bytes = 0;
    datas.buffer = malloc(datas.size + 1);
    if (datas.buffer == NULL)
        return -1;
    if (ft_read(fd, &datas) != -1)
    {
        number = parse_header(&datas);
        if (number != -1 && check_lines(&datas) == number)
            valide = 0;
    }
    if (valide == 0 && fillit(&datas) == -1)
        valide = -1;

    if (valide == 0)
        write(1, datas.buffer + datas.header, datas.bytes - datas.header);

    free(datas.buffer);
    return valide;
}

int verification(int fd)
{
    int valide = -1;

    if (fd != -1)
        valide = count_fd(fd);
    if (fd > 0)
        close(fd);
    if (valide == -1)
    {
        write(2, "map error\n", 10);
        return 1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    int i = 1, ret = 0;

    if (argc < 2)
        return verification(0);
    while (i < argc)
    {
        if (verification(open(argv[i], O_RDONLY)) == 1)
            ret = 1;
        i++;
    }
    return ret;
}
