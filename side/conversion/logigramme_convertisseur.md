# Logigramme complet : convertisseur de bases

Un logigramme par fonction, dans l'ordre : vue d'ensemble, fonctions principales, conversions, puis fonctions outils.
Pour les dessiner : coller chaque bloc dans <https://mermaid.live> (ou l'importer dans draw.io via _Arrange > Insert > Advanced > Mermaid_).

**Légende** : ovale = début / fin, parallélogramme = entrée / sortie (`scanf`, `printf`), rectangle = action, losange = décision.

## Sommaire

1. Vue d'ensemble
   - 1 bis. Logigramme général (toutes les fonctions)
2. `main`
3. `ft_show_menu`
4. `conversion`
5. `print_result`
6. `from_binary`
7. `from_octal`
8. `from_hexadecimal`
9. `from_decimal` (vue générale, cas binaire, cas octal / hexadécimal)
10. `group_to_bin`
11. `bin_to_group`
12. `to_decimal`
13. `hex_to_decimal`
14. `digits_to_str`
15. `correct_input`
16. `correct_hex`
17. `dec_to_hex`
18. `hex_to_dec`
19. `ft_power`
20. `ft_strdup`
21. `long_to_str`

---

## 1. Vue d'ensemble

```mermaid
flowchart TD
    A([Début]) --> B["main : choisir la base de départ"]
    B --> C["main : choisir la base d'arrivée"]
    C --> D["conversion : lire et vérifier le nombre"]
    D --> E{"Base de départ ?"}
    E -->|0| F["from_binary"]
    E -->|1| G["from_octal"]
    E -->|2| H["from_decimal"]
    E -->|3| I["from_hexadecimal"]
    F --> J["Résultat : chaîne allouée"]
    G --> J
    H --> J
    I --> J
    J --> K[/"print_result : afficher"/]
    K --> L["free du résultat"]
    L --> M([Fin])
```

---

## 1 bis. Logigramme général (toutes les fonctions en un seul schéma)

Flèches pleines = ordre d'exécution du programme. Flèches pointillées = « appelle cette fonction ».

```mermaid
flowchart TD
    A([Début]) --> B["main"]
    B --> C["ft_show_menu : base de départ"]
    C --> D{"start = 4 ?"}
    D -->|Oui| Z([Fin])
    D -->|Non| E["ft_show_menu : base d'arrivée"]
    E --> F{"goal = 4 ?"}
    F -->|Oui| Z
    F -->|Non| G["conversion(start, goal)"]

    G --> G1[/"Afficher 'Nombre à convertir :'"/]
    G1 --> H{"start = 3 ?"}
    H -->|Oui| I[/"Lire input (chaîne)"/]
    I --> J["correct_hex sur chaque caractère"]
    H -->|Non| K[/"Lire number"/]
    K --> L["correct_input(start, number)"]
    J --> M{"Saisie correcte ?"}
    L --> M
    M -->|Non| N[/"Afficher 'Le nombre entré est incorrect'"/]
    N --> G1
    M -->|Oui| O{"Base de départ ?"}

    O -->|0| P["from_binary(goal, number)"]
    O -->|1| Q["from_octal(goal, number)"]
    O -->|2| R["from_decimal(goal, number)"]
    O -->|3| S["from_hexadecimal(goal, input)"]

    P --> T{"out = NULL ?"}
    Q --> T
    R --> T
    S --> T
    T -->|Oui| U[/"Afficher 'Erreur inattendue'"/]
    U --> Z
    T -->|Non| V["print_result(input, start, out, goal)"]
    V --> W["free(out)"]
    W --> Z

    subgraph OUTILS["Fonctions outils appelées par les conversions"]
        LS["long_to_str"]
        SD["ft_strdup"]
        TD["to_decimal"]
        BG["bin_to_group"]
        GB["group_to_bin"]
        HD["hex_to_decimal"]
        DS["digits_to_str"]
        D2H["dec_to_hex"]
        H2D["hex_to_dec"]
        FP["ft_power"]
    end

    P -.-> LS
    P -.-> SD
    P -.-> BG
    P -.-> TD
    Q -.-> LS
    Q -.-> SD
    Q -.-> GB
    Q -.-> BG
    Q -.-> TD
    S -.-> GB
    S -.-> BG
    S -.-> HD
    S -.-> LS
    S -.-> SD
    R -.-> LS
    R -.-> FP
    R -.-> DS
    BG -.-> TD
    BG -.-> D2H
    GB -.-> H2D
    GB -.-> SD
    TD -.-> FP
    HD -.-> H2D
    HD -.-> FP
    DS -.-> D2H
```

---

## 2. `main`

```mermaid
flowchart TD
    A([Début]) --> B["start = ft_show_menu : base de DÉPART"]
    B --> C{"start = 4 ?"}
    C -->|Oui| Z([Fin])
    C -->|Non| D["goal = ft_show_menu : base d'ARRIVÉE"]
    D --> E{"goal = 4 ?"}
    E -->|Oui| Z
    E -->|Non| F["conversion(start, goal)"]
    F --> Z
```

---

## 3. `ft_show_menu(title)`

```mermaid
flowchart TD
    A([Début]) --> B[/"Afficher le titre et les choix 0 à 4"/]
    B --> C[/"Afficher 'Choix :' puis lire choice"/]
    C --> D{"choice entre 0 et 4 ?"}
    D -->|Non| E[/"Afficher le message d'erreur"/]
    E --> C
    D -->|Oui| F["Retourner choice"]
    F --> Z([Fin])
```

---

## 4. `conversion(start, goal)`

```mermaid
flowchart TD
    A([Début]) --> B[/"Afficher 'Nombre à convertir :'"/]
    B --> C{"start = 3 ?"}
    C -->|Oui : hexadécimal| D[/"Lire input (chaîne)"/]
    D --> D1{"Lecture réussie ?"}
    D1 -->|Non| Z([Fin])
    D1 -->|Oui| D2["correct = 1, i = 0"]
    D2 --> D3{"input[i] existe ?"}
    D3 -->|Oui| D4{"correct_hex(input[i]) ?"}
    D4 -->|Non| D5["correct = 0"]
    D4 -->|Oui| D6["i = i + 1"]
    D5 --> D6
    D6 --> D3
    D3 -->|Non| G
    C -->|Non| E[/"Lire number"/]
    E --> E1{"Lecture réussie ?"}
    E1 -->|Non| Z
    E1 -->|Oui| E2["correct = correct_input(start, number)"]
    E2 --> E3["input = number écrit en texte"]
    E3 --> G{"correct ?"}
    G -->|Non| H[/"Afficher 'Le nombre entré est incorrect'"/]
    H --> B
    G -->|Oui| I{"start ?"}
    I -->|0| J["out = from_binary(goal, number)"]
    I -->|1| K["out = from_octal(goal, number)"]
    I -->|2| L["out = from_decimal(goal, number)"]
    I -->|3| M["out = from_hexadecimal(goal, input)"]
    I -->|autre| N["out = NULL"]
    J --> O{"out = NULL ?"}
    K --> O
    L --> O
    M --> O
    N --> O
    O -->|Oui| P[/"Afficher 'Erreur inattendue'"/]
    P --> Z
    O -->|Non| Q[/"print_result(input, start, out, goal)"/]
    Q --> R["free(out)"]
    R --> Z
```

---

## 5. `print_result(input, start, out, goal)`

```mermaid
flowchart TD
    A([Début]) --> B[/"Afficher : input, (nom de la base de départ), ' --> '"/]
    B --> C[/"Afficher : out, (nom de la base d'arrivée), puis deux retours à la ligne"/]
    C --> Z([Fin])
```

---

## 6. `from_binary(goal, number)`

```mermaid
flowchart TD
    A([Début]) --> B["bin = long_to_str(number)"]
    B --> C{"bin = NULL ?"}
    C -->|Oui| Z1(["Retourner NULL"])
    C -->|Non| D{"goal ?"}
    D -->|0 : binaire| E["result = ft_strdup(bin)"]
    D -->|1 : octal| F["result = bin_to_group(bin, 3)"]
    D -->|2 : décimal| G["result = long_to_str(to_decimal(number, 2))"]
    D -->|3 : hexa| H["result = bin_to_group(bin, 4)"]
    D -->|autre| I["result = NULL"]
    E --> J["free(bin)"]
    F --> J
    G --> J
    H --> J
    I --> J
    J --> K["Retourner result"]
    K --> Z([Fin])
```

---

## 7. `from_octal(goal, number)`

```mermaid
flowchart TD
    A([Début]) --> B["src = long_to_str(number)"]
    B --> C{"src = NULL ?"}
    C -->|Oui| Z1(["Retourner NULL"])
    C -->|Non| D{"goal ?"}
    D -->|0 : binaire| E["result = group_to_bin(src, 3)"]
    D -->|1 : octal| F["result = ft_strdup(src)"]
    D -->|2 : décimal| G["result = long_to_str(to_decimal(number, 8))"]
    D -->|3 : hexa| H["bin = group_to_bin(src, 3)"]
    H --> H1{"bin = NULL ?"}
    H1 -->|Non| H2["result = bin_to_group(bin, 4)"]
    H1 -->|Oui| H3["free(bin)"]
    H2 --> H3
    D -->|autre| I["result = NULL"]
    E --> J["free(src)"]
    F --> J
    G --> J
    H3 --> J
    I --> J
    J --> K["Retourner result"]
    K --> Z([Fin])
```

---

## 8. `from_hexadecimal(goal, str)`

```mermaid
flowchart TD
    A([Début]) --> D{"goal ?"}
    D -->|0 : binaire| E["result = group_to_bin(str, 4)"]
    D -->|1 : octal| F["bin = group_to_bin(str, 4)"]
    F --> F1{"bin = NULL ?"}
    F1 -->|Non| F2["result = bin_to_group(bin, 3)"]
    F1 -->|Oui| F3["free(bin)"]
    F2 --> F3
    D -->|2 : décimal| G["result = long_to_str(hex_to_decimal(str))"]
    D -->|3 : hexa| H["result = ft_strdup(str)"]
    H --> H1["i = 0"]
    H1 --> H2{"result existe et result[i] existe ?"}
    H2 -->|Oui| H3["result[i] = majuscule de result[i]"]
    H3 --> H4["i = i + 1"]
    H4 --> H2
    H2 -->|Non| K
    D -->|autre| I["result = NULL"]
    E --> K["Retourner result"]
    F3 --> K
    G --> K
    I --> K
    K --> Z([Fin])
```

---

## 9. `from_decimal(goal, number)`

### 9.a Vue générale

```mermaid
flowchart TD
    A([Début]) --> B{"goal = 2 ou number = 0 ?"}
    B -->|Oui| C["Retourner long_to_str(number)"]
    C --> Z([Fin])
    B -->|Non| D{"goal ?"}
    D -->|0 : binaire| E["Cas binaire (9.b)"]
    D -->|1 : octal| F["Cas octal (9.c avec base = 8, chiffre max = 7)"]
    D -->|3 : hexa| G["Cas hexadécimal (9.c avec base = 16, chiffre max = 15)"]
    D -->|autre| H["Retourner NULL"]
    E --> I["Retourner digits_to_str(digits, table_size)"]
    F --> I
    G --> I
    I --> Z
    H --> Z
```

### 9.b Cas binaire

```mermaid
flowchart TD
    A([Début du cas binaire]) --> B["i = number"]
    B --> C{"i > 0 ?"}
    C -->|Non| Z(["Sortie : digits_to_str(digits, table_size)"])
    C -->|Oui| D["cummulation = 0, power = 0"]
    D --> E{"cummulation ≤ i ?"}
    E -->|Non| H
    E -->|Oui| F["cummulation = ft_power(2, power)"]
    F --> G{"cummulation + ft_power(2, power) > i ?"}
    G -->|Oui| H{"i = number ? (premier tour)"}
    G -->|Non| G1["power = power + 1"]
    G1 --> E
    H -->|Oui| I["digits = calloc(power + 1)"]
    I --> I1{"digits = NULL ?"}
    I1 -->|Oui| I2[/"Afficher 'pas assez d'espace RAM'"/]
    I2 --> Z1(["Retourner NULL"])
    I1 -->|Non| I3["table_size = power + 1"]
    I3 --> J
    H -->|Non| J["digits[power] = 1"]
    J --> K["i = i - cummulation"]
    K --> C
```

### 9.c Cas octal (base = 8, chiffre max = 7) et hexadécimal (base = 16, chiffre max = 15)

```mermaid
flowchart TD
    A([Début du cas octal ou hexa]) --> B["i = number"]
    B --> C{"i > 0 ?"}
    C -->|Non| Z(["Sortie : digits_to_str(digits, table_size)"])
    C -->|Oui| D["cummulation = 0, power = 0, number_on_index = 1"]
    D --> E{"cummulation × number_on_index < i ?"}
    E -->|Non| K{"i = number ? (premier tour)"}
    E -->|Oui| F["cummulation = ft_power(base, power)"]
    F --> G{"ft_power(base, power + 1) ≤ i ?"}
    G -->|Oui| G1["power = power + 1"]
    G -->|Non| G2["number_on_index = plus grand j de 1 à chiffre max<br/>tel que cummulation × j ≤ i"]
    G1 --> H
    G2 --> H{"ft_power(base, power + 1) > i<br/>et cummulation × (number_on_index + 1) > i ?"}
    H -->|Oui : sortir du while| K
    H -->|Non| E
    K -->|Oui| L["digits = calloc(power + 1)"]
    L --> L1{"digits = NULL ?"}
    L1 -->|Oui| L2[/"Afficher 'pas assez d'espace RAM'"/]
    L2 --> Z1(["Retourner NULL"])
    L1 -->|Non| L3["table_size = power + 1"]
    L3 --> M
    K -->|Non| M["digits[power] = number_on_index"]
    M --> N["i = i - cummulation × number_on_index"]
    N --> C
```

---

## 10. `group_to_bin(src, size)`

```mermaid
flowchart TD
    A([Début]) --> B["len = strlen(src), index = len × size, start = 0"]
    B --> C["tmp = calloc(len × size + 1)"]
    C --> D{"tmp = NULL ?"}
    D -->|Oui| Z1(["Retourner NULL"])
    D -->|Non| E["i = len - 1"]
    E --> F{"i ≥ 0 ?"}
    F -->|Oui| G["value = hex_to_dec(src[i]), cpt = size"]
    G --> H{"cpt > 0 ?"}
    H -->|Oui| I["index = index - 1<br/>tmp[index] = (value % 2) en caractère"]
    I --> I1["value = value / 2, cpt = cpt - 1"]
    I1 --> H
    H -->|Non| J["i = i - 1"]
    J --> F
    F -->|Non| K{"tmp[start] = '0' et tmp[start + 1] n'est pas la fin ?"}
    K -->|Oui| L["start = start + 1"]
    L --> K
    K -->|Non| M["out = ft_strdup(tmp + start)"]
    M --> N["free(tmp)"]
    N --> O["Retourner out"]
    O --> Z([Fin])
```

---

## 11. `bin_to_group(bin, size)`

```mermaid
flowchart TD
    A([Début]) --> B["len = strlen(bin), table_size = 0, index = 0"]
    B --> C["i = len"]
    C --> D{"i > 0 ?"}
    D -->|Oui| E["table_size = table_size + 1, i = i - size"]
    E --> D
    D -->|Non| F["out = calloc(table_size + 1)"]
    F --> G{"out = NULL ?"}
    G -->|Oui| Z1(["Retourner NULL"])
    G -->|Non| H["i = len"]
    H --> I{"i > 0 ?"}
    I -->|Non| Y["Retourner out"]
    Y --> Z([Fin])
    I -->|Oui| J["package = 0, start = i - size"]
    J --> K{"start < 0 ?"}
    K -->|Oui| K1["start = 0"]
    K1 --> L
    K -->|Non| L["j = start"]
    L --> M{"j < i ?"}
    M -->|Oui| N["chiffre = bin[j] - '0'<br/>package = package × 10 + chiffre"]
    N --> N1["j = j + 1"]
    N1 --> M
    M -->|Non| O["out[table_size - 1 - index] =<br/>dec_to_hex(to_decimal(package, 2))"]
    O --> P["index = index + 1, i = i - size"]
    P --> I
```

---

## 12. `to_decimal(number, base)`

```mermaid
flowchart TD
    A([Début]) --> B["result = 0, power = 0, i = number"]
    B --> C{"i > 0 ?"}
    C -->|Oui| D["result = result + (i % 10) × ft_power(base, power)"]
    D --> E["power = power + 1, i = i / 10"]
    E --> C
    C -->|Non| F["Retourner result"]
    F --> Z([Fin])
```

---

## 13. `hex_to_decimal(str)`

```mermaid
flowchart TD
    A([Début]) --> B["result = 0, power = 0, i = strlen(str) - 1"]
    B --> C{"i ≥ 0 ?"}
    C -->|Oui| D["result = result + hex_to_dec(str[i]) × ft_power(16, power)"]
    D --> E["power = power + 1, i = i - 1"]
    E --> C
    C -->|Non| F["Retourner result"]
    F --> Z([Fin])
```

---

## 14. `digits_to_str(digits, size)`

```mermaid
flowchart TD
    A([Début]) --> B["out = calloc(size + 1)"]
    B --> C{"out = NULL ?"}
    C -->|Oui| G
    C -->|Non| D["k = 0"]
    D --> E{"k < size ?"}
    E -->|Oui| F["out[k] = dec_to_hex(digits[size - 1 - k])<br/>k = k + 1"]
    F --> E
    E -->|Non| G["free(digits)"]
    G --> H["Retourner out"]
    H --> Z([Fin])
```

---

## 15. `correct_input(base_type, number)`

```mermaid
flowchart TD
    A([Début]) --> B["min_value = 0"]
    B --> C{"number < 0 ?"}
    C -->|Oui| Z0(["Retourner 0"])
    C -->|Non| D{"base_type ?"}
    D -->|0| E["max_value = 1"]
    D -->|1| F["max_value = 7"]
    D -->|autre| G["max_value = 9"]
    E --> H["i = number"]
    F --> H
    G --> H
    H --> I{"i > 0 ?"}
    I -->|Non| Z1(["Retourner 1"])
    I -->|Oui| J{"i % 10 < min_value ou i % 10 > max_value ?"}
    J -->|Oui| Z0
    J -->|Non| K["i = i / 10"]
    K --> I
```

---

## 16. `correct_hex(n)`

```mermaid
flowchart TD
    A([Début]) --> B["maj = majuscule de n"]
    B --> C["is_digit = (n entre 48 et 57)"]
    C --> D["is_alpha = (maj entre 65 et 70)"]
    D --> E["Retourner is_digit ou is_alpha"]
    E --> Z([Fin])
```

---

## 17. `dec_to_hex(number)`

```mermaid
flowchart TD
    A([Début]) --> B{"number ≤ 9 ?"}
    B -->|Oui| C["Retourner le caractère number + 48 : '0' à '9'"]
    B -->|Non| D["Retourner le caractère number + 55 : 'A' à 'F'"]
    C --> Z([Fin])
    D --> Z
```

---

## 18. `hex_to_dec(c)`

```mermaid
flowchart TD
    A([Début]) --> B{"c entre '0' et '9' ?"}
    B -->|Oui| C["Retourner c - '0'"]
    B -->|Non| D["Retourner majuscule(c) - 'A' + 10"]
    C --> Z([Fin])
    D --> Z
```

---

## 19. `ft_power(number, power)`

```mermaid
flowchart TD
    A([Début]) --> B["result = 1, i = 0"]
    B --> C{"i < power ?"}
    C -->|Oui| D["result = result × number"]
    D --> E["i = i + 1"]
    E --> C
    C -->|Non| F["Retourner result"]
    F --> Z([Fin])
```

---

## 20. `ft_strdup(src)`

```mermaid
flowchart TD
    A([Début]) --> B["copy = calloc(strlen(src) + 1)"]
    B --> C{"copy = NULL ?"}
    C -->|Non| D["Copier src dans copy"]
    D --> E
    C -->|Oui| E["Retourner copy"]
    E --> Z([Fin])
```

---

## 21. `long_to_str(number)`

```mermaid
flowchart TD
    A([Début]) --> B["out = calloc(21)"]
    B --> C{"out = NULL ?"}
    C -->|Non| D["Écrire number en texte dans out"]
    D --> E
    C -->|Oui| E["Retourner out"]
    E --> Z([Fin])
```
