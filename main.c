#include <stdio.h>
#include <string.h>

size_t ft_strlen(const char *s);
size_t ft_write(int fd, const void *buf, size_t len);
char *ft_strcpy(char *dst, const char *src);


int main(void)
{
    char *tests[] = {"", "a", "Hello, World", "42 Paris"};
    for (int i = 0; i < 4; i++)
        printf("\"%s\" : ft=%zu  vrai=%zu\n", tests[i], ft_strlen(tests[i]), strlen(tests[i]));

    char *src = "Ceci est un test";
    char dst[50];
    ft_strcpy(dst, src);
    printf("%s\n", dst);

    char *ret = ft_strcpy(dst, src);
printf("%s | retour ok : %d\n", dst, ret == dst);

    ssize_t r1 = ft_write(1, "salut\n", 6);
ssize_t r2 = ft_write(-1, "salut\n", 6);
printf("r1 = %zd, r2 = %zd\n", r1, r2);
}