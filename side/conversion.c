#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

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
        printf("Choisissez un nombre de 0 à 3 !\n");
    }
    return choice;
}

long ft_power(int number, int power)
{
    int result = 0;

    if (power == 0)
        return 1;

    for (int i = 1; i <= power; i++)
    {
        if (result == 0)
            result++;
        result *= number;
    }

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
    else if (base_type == 2)
        max_value = 9;

    for (long i = number; i > 0; i /= 10)
        if (base_type == 3)
        {
            if (!(correct_hex(i % 10)))
                return 0;
        }
        else
        {
            if (i % 10 < min_value || i % 10 > max_value)
                return 0;
        }
    return 1;
}

char dec_to_hex(int number)
{
    if (number <= 9)
        return (char)(number + 48);
    else
        return (char)(number + 55);
}

long from_binary(int goal, long number, int write_on_screen)
{
    long result = 0;
    int power = 0;
    size_t table_size = 1;

    if (write_on_screen)
        printf("%ld en BINAIRE --> ", number);

    switch (goal)
    {
        // Cas du binaire, dans ce cas on retourne le nombre tel quel
    case 0:
        printf("%ld en BINAIRE\n\n", number);
        break;

    // Cas de l'octale
    case 1:
        if (number == 0 && write_on_screen)
        {
            printf("0 en OCTALE\n");
            break;
        }
        for (long i = number; i > 0; i /= 1000)
        {
            result += from_binary(2, i % 1000, 0) * ft_power(10, power);
            power++;
        }
        printf("%ld en OCTALE\n\n", result);
        break;

    // Cas d'un décimal
    case 2:
        if (number == 0 && write_on_screen)
        {
            printf("0 en DéCIMALE\n");
            break;
        }
        for (long i = number; i > 0; i /= 10)
        {
            result += (i % 10) * ft_power(2, power);
            power++;
        }
        if (write_on_screen)
            printf("%ld en DéCIMALE\n\n", result);
        break;

    // Cas d'un héxadécimale
    case 3:
        if (number == 0 && write_on_screen)
        {
            printf("0 en HéXADéCIMALE\n");
            break;
        }
        for (long i = number; i % 10000 > 0; i /= 10000)
        {
            if (i == number)
                continue;
            table_size++;
        }

        char *result_hex = calloc(table_size, sizeof(*result_hex));
        if (!result_hex)
        {
            printf("Une erreur s'est produite, pas assez d'espace RAM");
            return 0;
        }

        int index = 0;
        for (int i = number; i > 0; i /= 10000)
        {
            result_hex[index] = dec_to_hex(from_binary(2, i % 10000, 0));
            index++;
        }

        for (int i = index; i >= 0; i--)
            printf("%c", result_hex[i]);

        printf(" en HéXADéCIMALE\n\n");
        free(result_hex);
        break;
    default:
        printf("Erreur inattendue lors de la conversion\n");
        break;
    }
    return result;
}

/*
long from_octal(int goal, long number, int write_on_screen)
{
                long result = 0;
                int power = 0;

                if (write_on_screen)
                                printf("%ld en OCTALE --> ", number);

                switch (goal)
                {

                // Cas du binaire
                case 0:
                                printf("%ld en BINAIRE\n\n", number);
                                break;

                // Cas de l'octale, dans ce cas on retourne le nombre tel quel
                case 1:
                                printf("%ld en OCTALE\n\n", number);

                // Cas d'un décimal
                case 2:
                                for (long i = number; i > 0; i /= 10)
                                {
                                                result += (i % 10) * ft_power(2,
power); power++;
                                }
                                if (write_on_screen)
                                                printf("%ld en DéCIMALE\n\n",
result); break;

                // Cas d'un héxadécimale
                case 3:
                                size_t table_size = 1;
                                for (long i = number; i % 10000 > 0; i /= 10000)
                                {
                                                if (i == number)
                                                                continue;
                                                table_size++;
                                }

                                char *result_hex = calloc(table_size,
sizeof(*result_hex)); if (!result_hex)
                                {
                                                printf("Une erreur s'est
produite, pas assez d'espace RAM"); return 0;
                                }
                                int index = 0;
                                for (int i = number; i > 0; i /= 10000)
                                {
                                                result_hex[index] =
dec_to_hex(from_binary(2, i % 10000, 0)); index++;
                                }

                                for (int i = index; i >= 0; i--)
                                {
                                                printf("%c", result_hex[i]);
                                }

                                printf(" en HéXADéCIMALE\n\n");
                                free(result_hex);
                                break;
                default:
                                printf("Erreur inattendue lors de la
conversion\n"); break;
                }
                return result;
} */

long from_decimal(int goal, lNULLng number, char *out)
{
    long result = 0;
    int power = 0;
    int cummulation = 0;
    size_t table_size = 1;
    int *result_bin = NULL;
    char *result_hex = NULL;
    int number_on_index = 1;

    if (write_on_screen)
        printf("%ld en DéCIMALE --> ", number);

    switch (goal)
    {
    // Cas du binaire
    case 0:
    {
        if (number == 0 && write_on_screen)
        {
            printf("0 en BINAIRE\n");
            break;
        }

        for (int i = number; i > 0; i -= cummulation)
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
                result_bin = calloc(power + 1, sizeof(*result_bin));
                if (!result_bin)
                {
                    printf("Une erreur s'est produite, pas assez d'espace RAM");
                    return 0;
                }

                table_size = power + 1;
            }
            result_bin[power] = 1;
        }

        if (write_on_screen)
        {
            for (int i = (int)table_size - 1; i >= 0; i--)
                printf("%d", result_bin[i]);
            printf(" en BINAIRE\n\n");
            free(result_bin);
            result_bin = NULL;
        }
        break;
    }

    // Cas de l'octale
    case 1:
    {
        if (number == 0 && write_on_screen)
        {
            printf("0 en OCTALE\n");
            break;
        }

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
                result_bin = calloc(power + 1, sizeof(*result_bin));
                if (!result_bin)
                {
                    printf("Une erreur s'est produite, pas assez d'espace RAM");
                    return 0;
                }

                table_size = power + 1;
            }
            result_bin[power] = number_on_index;
        }

        if (!write_on_screen)
        {
            free(result_bin);
            result_bin = NULL;
            break;
        }

        for (int i = (int)table_size - 1; i >= 0; i--)
            printf("%d", result_bin[i]);

        printf(" en OCTALE\n\n");
        free(result_bin);
        result_bin = NULL;
        break;
    }

    // Cas d'un décimal, dans ce cas on retourne le nombre tel quel
    case 2:
    {
        printf("%ld en DéCIMALE\n\n", number);
        break;
    }

    // Cas d'un héxadécimale
    case 3:
    {
        if (number == 0 && write_on_screen)
        {
            printf("0 en HéXADéCIMALE\n");
            break;
        }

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
                    for (int j = 1; cummulation * j <= i && j <= 16; j++)
                        number_on_index = j;
                }
                if (ft_power(16, power + 1) > i &&
                    cummulation * (number_on_index + 1) > i)
                    break;
            }
            if (i == number)
            {
                result_hex = calloc(power + 1, sizeof(*result_hex));
                if (!result_hex)
                {
                    printf("Une erreur s'est produite, pas assez d'espace RAM");
                    return 0;
                }

                table_size = power + 1;
            }
            result_hex[power] = dec_to_hex(number_on_index);
        }

        for (int i = (int)table_size - 1; i >= 0; i--)
            printf("%c", result_hex[i]);

        printf(" en HéXADéCIMALE\n\n");
        free(result_hex);
        result_hex = NULL;
        break;
    }
    default:
    {
        printf("Erreur inattendue lors de la conversion\n");
    }
    }
    return result;
}

long from_octal(int goal, long number, int write_on_screen)
{
    long result = 0;
    int power = 0;
    int index = 0;
    size_t table_size = 1;
    int *result_bin = NULL;

    if (write_on_screen)
        printf("%ld en BINAIRE --> ", number);

    switch (goal)
    {
    case 0:
        if (number == 0 && write_on_screen)
        {
            printf("0 en HéXADéCIMALE\n");
            break;
        }
        for (long i = number; i % 10 > 0; i /= 10)
        {
            if (i == number)
                continue;
            table_size++;
        }

        char *result_bin = calloc(table_size * 3, sizeof(*result_bin));
        if (!result_bin)
        {
            printf("Une erreur s'est produite, pas assez d'espace RAM");
            return 0;
        }

        for (long i = number; i % 10 > 0; i /= 10)
        {
            int res = from_decimal(0, i % 10, NULL);
            int cpt = 3;
            while (cpt > 0)
            {
                result_bin[index++] = res % 10;
                res /= 10;
                cpt--;
            }
        }

        free(result_bin);
        break;

    case 1:
        // Cas d'un octal, dans ce cas on retourne le nombre tel quel
        {
            printf("%ld en OCTALE\n\n", number);
            break;
        }
    case 2:

        break;
    case 3:

        break;

    default:
        break;
    }

    return result;
}

void conversion(int start, int goal)
{
    long number;
    char number_hex[40];
    int correct = 0;

    printf("Nombre à convertir : ");
    if (start == 3)
    {
        int r;
        while ((r = scanf("%39s", number_hex)) != 1)
        {
            if (r == EOF)
                return;
            printf("Erreur lors de la saisie.");
        }
    }
    else
        scanf("%ld", &number);

    do
    {
        correct = correct_input(start, number);
        if (!correct)
            printf("Le nombre entré est incorrect, veuillez réessayer !\n");
    } while (!correct);

    switch (start)
    {
    case 0:
        from_binary(goal, number, 1);
        break;

    case 1:
        from_octal(goal, number, 1);
        break;

    case 2:
        from_decimal(goal, number, 1);
        break;
    // case 3:
    //     from_hexadecimal(goal);
    //     break;
    default:
        printf("Erreur inattendue !\n");
    }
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
