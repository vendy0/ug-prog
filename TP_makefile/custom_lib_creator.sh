for f in srcs/custom_*.c; do
    gcc -Wall -Wextra -Werror -c $f -o ${f%.c}.o
done
ar rcs customLib.a srcs/custom_*.o