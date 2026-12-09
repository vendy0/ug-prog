cd srcs
gcc -Wall -Wextra -Werror -c custom_*.c
ar rcs ../customLib.a custom_*.o