/*
** Tester for sort_int_tab.
**   cc -Wall -Wextra -Werror -g -fsanitize=address main.c sort_int_tab.c -o test && ./test
** Each array is malloc'd at its exact size, so AddressSanitizer catches any
** read past the end (classic trap: size - 1 with an unsigned size of 0).
*/
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void	sort_int_tab(int *tab, unsigned int size);

typedef struct s_test
{
	unsigned int	size;
	int				in[8];
	int				out[8];
}	t_test;

static const t_test	g_tests[] = {
	{5, {3, 1, 4, 1, 5}, {1, 1, 3, 4, 5}},
	{1, {42}, {42}},
	{0, {0}, {0}},
	{2, {2, 1}, {1, 2}},
	{5, {1, 2, 3, 4, 5}, {1, 2, 3, 4, 5}},
	{5, {5, 4, 3, 2, 1}, {1, 2, 3, 4, 5}},
	{4, {7, 7, 7, 7}, {7, 7, 7, 7}},
	{5, {0, -1, INT_MAX, INT_MIN, 7}, {INT_MIN, -1, 0, 7, INT_MAX}},
	{8, {-3, 8, 0, -3, 8, 1, 2, -9}, {-9, -3, -3, 0, 1, 2, 8, 8}},
};

static void	put_tab(const int *a, unsigned int size)
{
	printf("[");
	for (unsigned int i = 0; i < size; i++)
		printf(i ? ", %d" : "%d", a[i]);
	printf("]\n");
}

int	main(void)
{
	int	n = sizeof(g_tests) / sizeof(*g_tests);
	int	ok = 0;

	for (int i = 0; i < n; i++)
	{
		const t_test	*t = &g_tests[i];
		int				*tab = malloc(t->size * sizeof(int));
		int				good;

		memcpy(tab, t->in, t->size * sizeof(int));
		sort_int_tab(tab, t->size);
		good = memcmp(tab, t->out, t->size * sizeof(int)) == 0;
		ok += good;
		printf("%s test %2d: size %u ", good ? "OK" : "KO", i + 1, t->size);
		put_tab(t->in, t->size);
		if (!good)
		{
			printf("   expected: ");
			put_tab(t->out, t->size);
			printf("   got:      ");
			put_tab(tab, t->size);
		}
		free(tab);
	}
	printf("\n%d/%d passed\n", ok, n);
	return (ok != n);
}
