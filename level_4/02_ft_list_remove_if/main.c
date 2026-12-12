/*
** Tester for ft_list_remove_if. Needs your ft_list.h (see subject).
**   cc -std=c17 -Wall -Wextra -Werror -g -fsanitize=address main.c ft_list_remove_if.c -o test && ./test
** -std=c17: in C23, int (*cmp)() means "no parameters" and won't compile.
** AddressSanitizer reports a leak if a removed node is not freed.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ft_list.h"

void	ft_list_remove_if(t_list **begin_list, void *data_ref, int (*cmp)());

typedef struct s_test
{
	const char	*list[8];
	const char	*ref;
	const char	*expected[8];
}	t_test;

static const t_test	g_tests[] = {
	{{"a", "b", "a", "c", "a", NULL}, "a", {"b", "c", NULL}},
	{{"x", "x", "x", NULL}, "x", {NULL}},
	{{"1", "2", "3", NULL}, "4", {"1", "2", "3", NULL}},
	{{"rm", "keep", NULL}, "rm", {"keep", NULL}},
	{{"keep", "rm", NULL}, "rm", {"keep", NULL}},
	{{"a", "rm", "rm", "b", NULL}, "rm", {"a", "b", NULL}},
	{{"only", NULL}, "only", {NULL}},
	{{"only", NULL}, "other", {"only", NULL}},
	{{NULL}, "a", {NULL}},
};

static const char	*g_ref;
static int			g_bad_args;

/* Also checks that cmp is called as cmp(node->data, data_ref). */
static int	cmp(void *data, void *ref)
{
	if (ref != g_ref)
		g_bad_args = 1;
	return (strcmp(data, ref));
}

static void	put_list(t_list *l)
{
	for (; l; l = l->next)
		printf("\"%s\" -> ", (char *)l->data);
	printf("NULL\n");
}

static void	put_strs(const char *const *a)
{
	for (int i = 0; a[i]; i++)
		printf("\"%s\" -> ", a[i]);
	printf("NULL\n");
}

int	main(void)
{
	int	n = sizeof(g_tests) / sizeof(*g_tests);
	int	ok = 0;

	for (int i = 0; i < n; i++)
	{
		const t_test	*t = &g_tests[i];
		t_list			*head = NULL;
		t_list			**tail = &head;
		t_list			*l;
		int				good = 1;
		int				j;

		for (j = 0; t->list[j]; j++)
		{
			*tail = malloc(sizeof(t_list));
			(*tail)->data = (void *)t->list[j];
			(*tail)->next = NULL;
			tail = &(*tail)->next;
		}
		g_ref = t->ref;
		g_bad_args = 0;
		ft_list_remove_if(&head, (void *)t->ref, cmp);
		for (j = 0, l = head; good && t->expected[j]; j++, l = l->next)
			good = l && strcmp(l->data, t->expected[j]) == 0;
		good = good && l == NULL && !g_bad_args;
		ok += good;
		printf("%s test %2d: list ", good ? "OK" : "KO", i + 1);
		put_strs(t->list);
		printf("            remove \"%s\"\n", t->ref);
		if (!good)
		{
			if (g_bad_args)
				printf("   cmp was not called as cmp(node->data, data_ref)\n");
			printf("   expected: ");
			put_strs(t->expected);
			printf("   got:      ");
			put_list(head);
		}
		while (head)
		{
			l = head->next;
			free(head);
			head = l;
		}
	}
	ft_list_remove_if(NULL, "a", cmp);
	printf("OK NULL begin_list did not crash\n");
	printf("\n%d/%d passed\n", ok, n);
	return (ok != n);
}
