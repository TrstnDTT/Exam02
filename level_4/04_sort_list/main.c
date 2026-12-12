/*
** Tester for sort_list. Uses the list.h in this folder.
**   cc -Wall -Wextra -Werror -g -fsanitize=address main.c sort_list.c -o test && ./test
*/
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include "list.h"

t_list	*sort_list(t_list *lst, int (*cmp)(int, int));

static int	ascending(int a, int b)
{
	return (a <= b);
}

static int	descending(int a, int b)
{
	return (a >= b);
}

typedef struct s_test
{
	int		len;
	int		in[8];
	int		(*cmp)(int, int);
	int		out[8];
}	t_test;

static const t_test	g_tests[] = {
	{4, {3, 1, 2, 1}, ascending, {1, 1, 2, 3}},
	{1, {5}, ascending, {5}},
	{3, {1, 2, 3}, descending, {3, 2, 1}},
	{5, {1, 2, 3, 4, 5}, ascending, {1, 2, 3, 4, 5}},
	{5, {5, 4, 3, 2, 1}, ascending, {1, 2, 3, 4, 5}},
	{2, {2, 1}, ascending, {1, 2}},
	{3, {2, 2, 2}, ascending, {2, 2, 2}},
	{5, {0, -1, INT_MAX, INT_MIN, 7}, ascending, {INT_MIN, -1, 0, 7, INT_MAX}},
	{6, {4, 8, 1, 8, -3, 0}, descending, {8, 8, 4, 1, 0, -3}},
};

static void	put_ints(const int *a, int len)
{
	for (int i = 0; i < len; i++)
		printf("%d -> ", a[i]);
	printf("NULL\n");
}

static void	put_list(t_list *l)
{
	for (int i = 0; l && i < 20; l = l->next, i++)
		printf("%d -> ", l->data);
	printf(l ? "... (too long / loop?)\n" : "NULL\n");
}

int	main(void)
{
	int	n = sizeof(g_tests) / sizeof(*g_tests);
	int	ok = 0;

	for (int i = 0; i < n; i++)
	{
		const t_test	*t = &g_tests[i];
		t_list			*nodes[8];
		t_list			*head;
		t_list			*l;
		int				good = 1;
		int				j;

		for (j = 0; j < t->len; j++)
		{
			nodes[j] = malloc(sizeof(t_list));
			nodes[j]->data = t->in[j];
			nodes[j]->next = NULL;
			if (j)
				nodes[j - 1]->next = nodes[j];
		}
		head = sort_list(nodes[0], t->cmp);
		for (j = 0, l = head; good && j < t->len; j++, l = l->next)
			good = l && l->data == t->out[j];
		good = good && l == NULL;
		ok += good;
		printf("%s test %2d: %s ", good ? "OK" : "KO", i + 1,
			t->cmp == ascending ? "ascending " : "descending");
		put_ints(t->in, t->len);
		if (!good)
		{
			printf("   expected: ");
			put_ints(t->out, t->len);
			printf("   got:      ");
			put_list(head);
		}
		for (j = 0; j < t->len; j++) /* free the original nodes, whatever you relinked */
			free(nodes[j]);
	}
	printf("\n%d/%d passed\n", ok, n);
	return (ok != n);
}
