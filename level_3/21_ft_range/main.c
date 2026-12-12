/*
** Tester for ft_range.
**   cc -Wall -Wextra -Werror -g -fsanitize=address main.c ft_range.c -o test && ./test
** AddressSanitizer catches an array allocated too small.
*/
#include <stdio.h>
#include <stdlib.h>

int	*ft_range(int start, int end);

static const int	g_tests[][2] = {
	{1, 3}, {-1, 2}, {0, 0}, {0, -3}, {5, 5}, {-5, -5}, {3, 1},
	{-2, 2}, {10, -10}, {2147483645, 2147483647}, {-2147483648, -2147483646},
	{-2147483646, -2147483648},
};

static int	check(int start, int end)
{
	int		*got = ft_range(start, end);
	long	len = labs((long)end - start) + 1;
	int		step = start <= end ? 1 : -1;
	int		good = got != NULL;

	for (long i = 0; good && i < len; i++)
		good = got[i] == (int)(start + i * step);
	printf("%s ft_range(%d, %d)\n", good ? "OK" : "KO", start, end);
	if (!good)
	{
		printf("   expected:");
		for (long i = 0; i < len; i++)
			printf(" %d", (int)(start + i * step));
		printf("\n   got:     ");
		if (!got)
			printf(" NULL");
		for (long i = 0; got && i < len; i++)
			printf(" %d", got[i]);
		printf("\n");
	}
	free(got);
	return (good);
}

int	main(void)
{
	int	n = sizeof(g_tests) / sizeof(*g_tests);
	int	ok = 0;

	for (int i = 0; i < n; i++)
		ok += check(g_tests[i][0], g_tests[i][1]);
	printf("\n%d/%d passed\n", ok, n);
	return (ok != n);
}
