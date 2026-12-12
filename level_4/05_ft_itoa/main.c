/*
** Tester for ft_itoa.
**   cc -Wall -Wextra -Werror -g -fsanitize=address main.c ft_itoa.c -o test && ./test
** AddressSanitizer catches a buffer allocated one byte too small.
*/
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char	*ft_itoa(int nbr);

static const int	g_tests[] = {
	0, 1, -1, 9, 10, -10, 42, -7, 99, 100, -100, 12345, -98765,
	1000000000, -1000000000, 2147483647, -2147483647, -2147483648,
};

static int	check(int nb, int verbose)
{
	char	expected[16];
	char	*got = ft_itoa(nb);
	int		good;

	snprintf(expected, sizeof(expected), "%d", nb);
	good = got && strcmp(got, expected) == 0;
	if (verbose || !good)
		printf("%s ft_itoa(%d)\n", good ? "OK" : "KO", nb);
	if (!good)
		printf("   expected: \"%s\"\n   got:      %s%s%s\n", expected,
			got ? "\"" : "", got ? got : "NULL", got ? "\"" : "");
	free(got);
	return (good);
}

int	main(void)
{
	int		n = sizeof(g_tests) / sizeof(*g_tests);
	int		ok = 0;
	int		total = n;
	long	v;

	for (int i = 0; i < n; i++)
		ok += check(g_tests[i], 1);
	/* sweep: only failures are printed */
	for (v = INT_MIN; v <= INT_MAX; v += 2147483 + 7, total++)
		ok += check((int)v, 0);
	for (v = -1000; v <= 1000; v++, total++)
		ok += check((int)v, 0);
	printf("\n%d/%d passed (fixed cases + sweep)\n", ok, total);
	return (ok != total);
}
