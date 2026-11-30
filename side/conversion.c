#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *g_base_names[] = {"BINAIRE", "OCTALE", "DéCIMALE",
                                     "HéXADéCIMALE"};

int ft_show_menu(char *title)
{
    int choice;

    printf("==== %s =====\n", title);
    printf("0. Binaire\n");
    printf("1. Octale\n");
    printf("2. Décimale\n");
    printf("3. Hexadécimal\n");
    printf("4. Quitter\n");

    while (1)
    {
        printf("Choix : ");
        scanf("%d", &choice);
        if (choice >= 0 && choice <= 4)
            break;
        printf("Choisissez un nombre de 0 à 4 !\n");
    }
    return choice;
}

long ft_power(int number, int power)
{
    long result = 1;

    for (int i = 0; i < power; i++)
        result *= number;

    return result;
}

int correct_hex(int n)
{
    char maj = (char)toupper((unsigned char)n);

    int is_digit = (char)n >= 48 && (char)n <= 57;
    int is_alpha = (char)maj >= 65 && (char)maj <= 70;
    return (is_digit || is_alpha);
}

int correct_input(int base_type, long number)
{
    int max_value;
    int min_value = 0;

    if (number < 0)
        return 0;

    if (base_type == 0)
        max_value = 1;
    else if (base_type == 1)
        max_value = 7;
    else
        max_value = 9;

    for (long i = number; i > 0; i /= 10)
        if (i % 10 < min_value || i % 10 > max_value)
            return 0;
    return 1;
}

char dec_to_hex(int number)
{
    if (number <= 9)
        return (char)(number + 48);
    else
        return (char)(number + 55);
}

int hex_to_dec(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    return toupper((unsigned char)c) - 'A' + 10;
}

// Valeur décimale d'un hexadécimal écrit sous forme de chaîne (ex : "3E8")
long hex_to_decimal(const char *str)
{
    long result = 0;
    int power = 0;

    for (long i = (long)strlen(str) - 1; i >= 0; i--)
    {
        result += hex_to_dec(str[i]) * ft_power(16, power);
        power++;
    }
    return result;
}

/* ------------------------------------------------------------------ */
/* Petits outils : tout ce qui est renvoyé est alloué dynamiquement,   */
/* c'est à l'appelant (conversion) de faire le free.                   */
/* ------------------------------------------------------------------ */

char *ft_strdup(const char *src)
{
    char *copy = calloc(strlen(src) + 1, sizeof(*copy));

    if (copy)
        strcpy(copy, src);
    return copy;
}

char *long_to_str(long number)
{
    char *out = calloc(21, sizeof(*out));

    if (out)
        snprintf(out, 21, "%ld", number);
    return out;
}

// Valeur décimale d'un nombre écrit dans la base donnée (ex : 101, 2 --> 5)
long to_decimal(long number, int base)
{
    long result = 0;
    int power = 0;

    for (long i = number; i > 0; i /= 10)
    {
        result += (i % 10) * ft_power(base, power);
        power++;
    }
    return result;
}

// Transforme le tableau de chiffres (poids faible en premier) en chaîne,
// puis libère le tableau.
char *digits_to_str(int *digits, size_t size)
{
    char *out = calloc(size + 1, sizeof(*out));

    if (out)
        for (size_t k = 0; k < size; k++)
            out[k] = dec_to_hex(digits[size - 1 - k]);
    free(digits);
    return out;
}

char *group_to_bin(const char *src, int size)
{
    size_t len = strlen(src);
    size_t index = len * size;
    size_t start = 0;
    char *tmp = calloc(len * size + 1, sizeof(*tmp));
    char *out;

    if (!tmp)
        return NULL;

    for (long i = (long)len - 1; i >= 0; i--)
    {
        int value = hex_to_dec(src[i]);
        int cpt = size;

        while (cpt > 0)
        {
            tmp[--index] = (char)(value % 2 + '0');
            value /= 2;
            cpt--;
        }
    }

    while (tmp[start] == '0' && tmp[start + 1] != '\0')
        start++;
    out = ft_strdup(tmp + start);
    free(tmp);
    return out;
}

// On regroupe les bits de bin par paquets de size (octal : 3, hexa : 4)
// en partant de la droite, et chaque paquet est converti en un chiffre.
char *bin_to_group(const char *bin, int size)
{
    size_t len = strlen(bin);
    size_t table_size = 0;
    size_t index = 0;
    char *out;

    for (long i = (long)len; i > 0; i -= size)
        table_size++;

    out = calloc(table_size + 1, sizeof(*out));
    if (!out)
        return NULL;

    for (long i = (long)len; i > 0; i -= size)
    {
        long package = 0;
        long start = i - size;

        if (start < 0)
            start = 0;
        for (long j = start; j < i; j++)
        {
            int chiffre = bin[j] - '0';
            package = package * 10 + chiffre;
        }

        out[table_size - 1 - index] = dec_to_hex((int)to_decimal(package, 2));
        index++;
    }
    return out;
}

/* ------------------------------------------------------------------ */
/* Conversions : chacune renvoie le résultat (char * alloué) ou NULL.  */
/* ------------------------------------------------------------------ */

// number est un binaire écrit avec des 0 et des 1 (ex : 1101)
char *from_binary(int goal, long number)
{
    char *bin = long_to_str(number);
    char *result = NULL;

    if (!bin)
        return NULL;

    switch (goal)
    {
    // Cas du binaire, dans ce cas on retourne le nombre tel quel
    case 0:
        result = ft_strdup(bin);
        break;
    // Cas de l'octale : on regroupe les bits 3 par 3
    case 1:
        result = bin_to_group(bin, 3);
        break;
    // Cas d'un décimal
    case 2:
        result = long_to_str(to_decimal(number, 2));
        break;
    // Cas d'un héxadécimale : on regroupe les bits 4 par 4
    case 3:
        result = bin_to_group(bin, 4);
        break;
    default:
        break;
    }

    free(bin);
    return result;
}

// number est un octal écrit avec des chiffres de 0 à 7 (ex : 1750)
char *from_octal(int goal, long number)
{
    char *src = long_to_str(number);
    char *bin = NULL;
    char *result = NULL;

    if (!src)
        return NULL;

    switch (goal)
    {
    // Cas du binaire : chaque chiffre devient 3 bits
    case 0:
        result = group_to_bin(src, 3);
        break;
    // Cas de l'octale, dans ce cas on retourne le nombre tel quel
    case 1:
        result = ft_strdup(src);
        break;
    // Cas d'un décimal
    case 2:
        result = long_to_str(to_decimal(number, 8));
        break;
    // Cas d'un héxadécimale : octal --> binaire --> hexa
    case 3:
        bin = group_to_bin(src, 3);
        if (bin)
            result = bin_to_group(bin, 4);
        free(bin);
        break;
    default:
        break;
    }

    free(src);
    return result;
}

// str est un hexadécimal sous forme de chaîne (ex : 3E8)
char *from_hexadecimal(int goal, char *str)
{
    char *bin = NULL;
    char *result = NULL;

    switch (goal)
    {
    // Cas du binaire : chaque chiffre devient 4 bits
    case 0:
        result = group_to_bin(str, 4);
        break;
    // Cas de l'octale : hexa --> binaire --> octal
    case 1:
        bin = group_to_bin(str, 4);
        if (bin)
            result = bin_to_group(bin, 3);
        free(bin);
        break;
    // Cas d'un décimal
    case 2:
        result = long_to_str(hex_to_decimal(str));
        break;
    // Cas d'un héxadécimale, dans ce cas on retourne le nombre (en majuscules)
    case 3:
        result = ft_strdup(str);
        for (size_t i = 0; result && result[i]; i++)
            result[i] = (char)toupper((unsigned char)result[i]);
        break;
    default:
        break;
    }

    return result;
}

char *from_decimal(int goal, long number)
{
    int power = 0;
    long cummulation = 0;
    size_t table_size = 1;
    int *digits = NULL;
    int number_on_index = 1;

    // Cas d'un décimal (on retourne le nombre tel quel) ou du zéro
    if (goal == 2 || number == 0)
        return long_to_str(number);

    switch (goal)
    {
    // Cas du binaire
    case 0:
    {
        for (long i = number; i > 0; i -= cummulation)
        {
            cummulation = 0;
            power = 0;

            while (cummulation <= i)
            {
                cummulation = ft_power(2, power);
                if (cummulation + ft_power(2, power) > i)
                    break;
                power++;
            }
            if (i == number)
            {
                digits = calloc(power + 1, sizeof(*digits));
                if (!digits)
                {
                    printf("Une erreur s'est produite, pas assez d'espace RAM");
                    return NULL;
                }

                table_size = power + 1;
            }
            digits[power] = 1;
        }
        return digits_to_str(digits, table_size);
    }

    // Cas de l'octale
    case 1:
    {
        for (long i = number; i > 0; i -= cummulation * number_on_index)
        {
            cummulation = 0;
            power = 0;
            number_on_index = 1;

            while (cummulation * number_on_index < i)
            {
                cummulation = ft_power(8, power);
                if (ft_power(8, power + 1) <= i)
                    power++;
                else
                {
                    for (int j = 1; cummulation * j <= i && j <= 7; j++)
                        number_on_index = j;
                }
                if (ft_power(8, power + 1) > i &&
                    cummulation * (number_on_index + 1) > i)
                    break;
            }
            if (i == number)
            {
                digits = calloc(power + 1, sizeof(*digits));
                if (!digits)
                {
                    printf("Une erreur s'est produite, pas assez d'espace RAM");
                    return NULL;
                }

                table_size = power + 1;
            }
            digits[power] = number_on_index;
        }
        return digits_to_str(digits, table_size);
    }

    // Cas d'un héxadécimale
    case 3:
    {
        for (long i = number; i > 0; i -= cummulation * number_on_index)
        {
            cummulation = 0;
            power = 0;
            number_on_index = 1;

            while (cummulation * number_on_index < i)
            {
                cummulation = ft_power(16, power);
                if (ft_power(16, power + 1) <= i)
                    power++;
                else
                {
                    for (int j = 1; cummulation * j <= i && j <= 15; j++)
                        number_on_index = j;
                }
                if (ft_power(16, power + 1) > i &&
                    cummulation * (number_on_index + 1) > i)
                    break;
            }
            if (i == number)
            {
                digits = calloc(power + 1, sizeof(*digits));
                if (!digits)
                {
                    printf("Une erreur s'est produite, pas assez d'espace RAM");
                    return NULL;
                }

                table_size = power + 1;
            }
            digits[power] = number_on_index;
        }
        return digits_to_str(digits, table_size);
    }
    default:
        break;
    }
    return NULL;
}

// Affichage du résultat, un seul endroit pour tout le programme
void print_result(char *input, int start, char *out, int goal)
{
    printf("\n----------------------------------------\n");
    printf("  %s (%s)", input, g_base_names[start]);
    printf("    -->  %s (%s)\n", out, g_base_names[goal]);
    printf("----------------------------------------\n\n");
}

void conversion(int start, int goal)
{
    long number = 0;
    char input[40] = {0};
    char *out = NULL;
    int correct = 0;

    do
    {
        printf("Nombre à convertir : ");
        if (start == 3)
        {
            if (scanf("%39s", input) != 1)
                return;
            correct = 1;
            for (int i = 0; input[i]; i++)
                if (!correct_hex(input[i]))
                    correct = 0;
        }
        else
        {
            if (scanf("%ld", &number) != 1)
                return;
            correct = correct_input(start, number);
            snprintf(input, sizeof(input), "%ld", number);
        }
        if (!correct)
            printf("Le nombre entré est incorrect, veuillez réessayer !\n");
    } while (!correct);

    switch (start)
    {
    case 0:
        out = from_binary(goal, number);
        break;
    case 1:
        out = from_octal(goal, number);
        break;
    case 2:
        out = from_decimal(goal, number);
        break;
    case 3:
        out = from_hexadecimal(goal, input);
        break;
    default:
        break;
    }

    if (!out)
    {
        printf("Erreur inattendue lors de la conversion\n");
        return;
    }

    print_result(input, start, out, goal);
    free(out);
}

int main(void)
{
    int start, goal;

    start = ft_show_menu("Choisissez le chiffre qui \
correspond à la base de DéPART");
    if (start == 4)
        return 0;

    goal = ft_show_menu("Choisissez le chiffre qui \
correspond à la base de D'ARRIVéE");
    if (goal == 4)
        return 0;

    conversion(start, goal);

    return 0;
}