#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include "libasm.h"

#define GREEN	"\033[32m"
#define RED		"\033[31m"
#define RESET	"\033[0m"

static int	g_fails = 0;

static void	check(int ok, const char *name)
{
	if (ok)
		printf(GREEN "[OK]" RESET " %s\n", name);
	else
	{
		printf(RED "[KO]" RESET " %s\n", name);
		g_fails++;
	}
}

static int	sign(int n)
{
	return ((n > 0) - (n < 0));
}

static void	test_strlen(void)
{
	const char	*tests[] = {"", "a", "Hello, World", "42 Paris",
		"une chaine un peu plus longue pour voir si tout va bien"};
	char		name[128];

	printf("\n--- ft_strlen ---\n");
	for (size_t i = 0; i < sizeof(tests) / sizeof(*tests); i++)
	{
		snprintf(name, sizeof(name), "ft_strlen(\"%s\") = %zu (attendu %zu)",
			tests[i], ft_strlen(tests[i]), strlen(tests[i]));
		check(ft_strlen(tests[i]) == strlen(tests[i]), name);
	}
}

static void	test_strcpy(void)
{
	const char	*tests[] = {"", "a", "Hello, World", "42 Paris"};
	char		dst[100];
	char		name[128];
	char		*ret;

	printf("\n--- ft_strcpy ---\n");
	for (size_t i = 0; i < sizeof(tests) / sizeof(*tests); i++)
	{
		memset(dst, 'X', sizeof(dst));
		ret = ft_strcpy(dst, tests[i]);
		snprintf(name, sizeof(name), "ft_strcpy(dst, \"%s\") -> \"%s\"",
			tests[i], dst);
		check(strcmp(dst, tests[i]) == 0 && ret == dst, name);
	}
}

static void	test_strcmp(void)
{
	const char	*s1[] = {"abc", "abc", "abd", "", "a", "", "\x80", "a",
		"Hello", "Hello!"};
	const char	*s2[] = {"abc", "abd", "abc", "a", "", "", "a", "\x80",
		"Hello!", "Hello"};
	char		name[128];
	int			a;
	int			b;

	printf("\n--- ft_strcmp (on compare le signe) ---\n");
	for (size_t i = 0; i < sizeof(s1) / sizeof(*s1); i++)
	{
		a = ft_strcmp(s1[i], s2[i]);
		b = strcmp(s1[i], s2[i]);
		snprintf(name, sizeof(name), "ft_strcmp(\"%s\", \"%s\") = %d (libc %d)",
			s1[i], s2[i], a, b);
		check(sign(a) == sign(b), name);
	}
}

static void	test_write(void)
{
	ssize_t	r1;
	ssize_t	r2;
	int		e1;
	int		e2;

	printf("\n--- ft_write ---\n");
	r1 = ft_write(1, "  (ecrit par ft_write)\n", 23);
	r2 = write(1, "  (ecrit par write)\n", 20);
	check(r1 == 23 && r2 == 20, "ecriture sur stdout, valeur de retour");

	errno = 0;
	r1 = ft_write(-1, "x", 1);
	e1 = errno;
	errno = 0;
	r2 = write(-1, "x", 1);
	e2 = errno;
	printf("  fd invalide : ft = %zd errno %d | libc = %zd errno %d\n",
		r1, e1, r2, e2);
	check(r1 == r2 && e1 == e2, "fd invalide : retour -1 et errno");

	r1 = ft_write(1, "", 0);
	check(r1 == 0, "ecriture de 0 octet : retour 0");
}

static void	test_read(void)
{
	const char	*path = "/tmp/libasm_test.txt";
	const char	*content = "contenu du fichier de test";
	char		buf1[100];
	char		buf2[100];
	ssize_t		r1;
	ssize_t		r2;
	int			fd;
	int			e1;
	int			e2;

	printf("\n--- ft_read ---\n");
	fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	write(fd, content, strlen(content));
	close(fd);

	fd = open(path, O_RDONLY);
	r1 = ft_read(fd, buf1, 99);
	close(fd);
	fd = open(path, O_RDONLY);
	r2 = read(fd, buf2, 99);
	close(fd);
	if (r1 >= 0)
		buf1[r1] = '\0';
	if (r2 >= 0)
		buf2[r2] = '\0';
	printf("  ft lu %zd octets : \"%s\"\n", r1, buf1);
	check(r1 == r2 && strcmp(buf1, buf2) == 0, "lecture d'un fichier");

	fd = open(path, O_RDONLY);
	ft_read(fd, buf1, 99);
	r1 = ft_read(fd, buf1, 99);
	close(fd);
	check(r1 == 0, "fin de fichier : retour 0");

	errno = 0;
	r1 = ft_read(-1, buf1, 10);
	e1 = errno;
	errno = 0;
	r2 = read(-1, buf2, 10);
	e2 = errno;
	printf("  fd invalide : ft = %zd errno %d | libc = %zd errno %d\n",
		r1, e1, r2, e2);
	check(r1 == r2 && e1 == e2, "fd invalide : retour -1 et errno");
	unlink(path);
}

static void	test_strdup(void)
{
	const char	*tests[] = {"", "a", "Hello, World", "42 Paris"};
	char		name[128];
	char		*copy;

	printf("\n--- ft_strdup ---\n");
	for (size_t i = 0; i < sizeof(tests) / sizeof(*tests); i++)
	{
		copy = ft_strdup(tests[i]);
		snprintf(name, sizeof(name), "ft_strdup(\"%s\") -> \"%s\"",
			tests[i], copy ? copy : "(null)");
		check(copy && strcmp(copy, tests[i]) == 0 && copy != tests[i], name);
		free(copy);
	}
}

int	main(void)
{
	test_strlen();
	test_strcpy();
	test_strcmp();
	test_write();
	test_read();
	test_strdup();
	if (g_fails == 0)
		printf("\n" GREEN "Tous les tests sont passes." RESET "\n");
	else
		printf("\n" RED "%d test(s) en echec." RESET "\n", g_fails);
	return (g_fails != 0);
}