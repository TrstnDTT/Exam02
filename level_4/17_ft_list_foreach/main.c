/*
** Tester for ft_list_foreach. Needs your ft_list.h (see subject).
**   cc -Wall -Wextra -Werror -g -fsanitize=address main.c ft_list_foreach.c -o test && ./test
*/
#include <stdio.h>
#include <stdlib.h>
#include "ft_list.h"

void	ft_list_foreach(t_list *begin_list, void (*f)(void *));

static void	*g_seen[16];
static int	g_calls;

/* Records which data pointer it got, in call order, and doubles the int. */
static void	f(void *data)
{
	if (g_calls < 16)
		g_seen[g_calls] = data;
	g_calls++;
	*(int *)data *= 2;
}

typedef struct s_test
{
	int	len;
	int	in[8];
}	t_test;

static const t_test	g_tests[] = {
	{3, {1, 2, 3}},
	{1, {21}},
	{0, {0}},
	{5, {-1, 0, 5, 5, 100}},
};

int	main(void)
{
	int	n = sizeof(g_tests) / sizeof(*g_tests);
	int	ok = 0;

	for (int i = 0; i < n; i++)
	{
		const t_test	*t = &g_tests[i];
		int				vals[8];
		t_list			nodes[8];
		t_list			*head = t->len ? &nodes[0] : NULL;
		int				good;
		int				j;

		for (j = 0; j < t->len; j++)
		{
			vals[j] = t->in[j];
			nodes[j].data = &vals[j];
			nodes[j].next = j + 1 < t->len ? &nodes[j + 1] : NULL;
		}
		g_calls = 0;
		ft_list_foreach(head, f);
		good = g_calls == t->len;
		for (j = 0; good && j < t->len; j++)
			good = g_seen[j] == &vals[j] && vals[j] == t->in[j] * 2;
		ok += good;
		printf("%s test %2d: list of %d, f doubles each value\n",
			good ? "OK" : "KO", i + 1, t->len);
		if (!good)
		{
			printf("   f called %d times (expected %d)\n", g_calls, t->len);
			for (j = 0; j < t->len && j < g_calls && j < 16; j++)
				if (g_seen[j] != &vals[j])
					printf("   call %d got the wrong node's data (wrong order?)\n", j + 1);
		}
	}
	printf("\n%d/%d passed\n", ok, n);
	return (ok != n);
}
