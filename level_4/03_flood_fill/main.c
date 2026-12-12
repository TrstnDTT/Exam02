/*
** Tester for flood_fill. Needs your t_point.h (see subject).
**   cc -Wall -Wextra -Werror -g -fsanitize=address main.c flood_fill.c -o test && ./test
** Rows are allocated at their exact size, so AddressSanitizer catches any
** read or write outside the array.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "t_point.h"

void	flood_fill(char **tab, t_point size, t_point begin);

typedef struct s_test
{
	const char	*grid[8];
	t_point		size;
	t_point		begin;
	const char	*expected[8];
}	t_test;

static const t_test	g_tests[] = {
	{{"11111111", "10001001", "10010001", "10110001", "11100001"}, {8, 5}, {7, 4},
	 {"FFFFFFFF", "F000F00F", "F00F000F", "F0FF000F", "FFF0000F"}},
	{{"11111111", "10001001", "10010001", "10110001", "11100001"}, {8, 5}, {1, 1},
	 {"11111111", "1FFF1001", "1FF10001", "1F110001", "11100001"}},
	{{"0"}, {1, 1}, {0, 0}, {"F"}},
	{{"101", "010", "101"}, {3, 3}, {1, 1}, {"101", "0F0", "101"}},
	{{"101", "010", "101"}, {3, 3}, {0, 0}, {"F01", "010", "101"}},
	{{"aaa", "aaa"}, {3, 2}, {2, 1}, {"FFF", "FFF"}},
	{{"10", "10", "11", "01"}, {2, 4}, {0, 0}, {"F0", "F0", "FF", "0F"}},
	{{"11011"}, {5, 1}, {4, 0}, {"110FF"}},
	{{"1", "1", "0", "1"}, {1, 4}, {0, 3}, {"1", "1", "0", "F"}},
};

static void	put_grid(char **g, int h, const char *indent)
{
	for (int y = 0; y < h; y++)
		printf("%s%s\n", indent, g[y]);
}

int	main(void)
{
	int	n = sizeof(g_tests) / sizeof(*g_tests);
	int	ok = 0;

	for (int i = 0; i < n; i++)
	{
		const t_test	*t = &g_tests[i];
		char			**tab = malloc(sizeof(char *) * t->size.y);
		int				good = 1;
		int				y;

		for (y = 0; y < t->size.y; y++)
			tab[y] = strdup(t->grid[y]);
		flood_fill(tab, t->size, t->begin);
		for (y = 0; y < t->size.y; y++)
			good = good && strcmp(tab[y], t->expected[y]) == 0;
		ok += good;
		printf("%s test %2d: size {%d, %d}, begin {%d, %d}\n", good ? "OK" : "KO",
			i + 1, t->size.x, t->size.y, t->begin.x, t->begin.y);
		if (!good)
		{
			printf("   input:\n");
			put_grid((char **)t->grid, t->size.y, "      ");
			printf("   expected:\n");
			put_grid((char **)t->expected, t->size.y, "      ");
			printf("   got:\n");
			put_grid(tab, t->size.y, "      ");
		}
		for (y = 0; y < t->size.y; y++)
			free(tab[y]);
		free(tab);
	}
	printf("\n%d/%d passed\n", ok, n);
	return (ok != n);
}
