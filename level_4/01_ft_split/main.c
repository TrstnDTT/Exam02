/*
** Tester for ft_split.
**   cc -Wall -Wextra -Werror -g -fsanitize=address main.c ft_split.c -o test && ./test
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char	**ft_split(char *str);

typedef struct s_test
{
	const char	*input;
	const char	*expected[8];
}	t_test;

static const t_test	g_tests[] = {
	{"Hello world", {"Hello", "world", NULL}},
	{"  \t one\n\ntwo   three\t", {"one", "two", "three", NULL}},
	{"42", {"42", NULL}},
	{"", {NULL}},
	{" \t\n  ", {NULL}},
	{"a", {"a", NULL}},
	{"   lead", {"lead", NULL}},
	{"trail   ", {"trail", NULL}},
	{"x\ty\nz", {"x", "y", "z", NULL}},
	{"a b c d e f g", {"a", "b", "c", "d", "e", "f", "g", NULL}},
	{"!@# $%^ ,.", {"!@#", "$%^", ",.", NULL}},
};

static void	put_esc(const char *s)
{
	putchar('"');
	for (; *s; s++)
	{
		if (*s == '\n')
			printf("\\n");
		else if (*s == '\t')
			printf("\\t");
		else
			putchar(*s);
	}
	putchar('"');
}

static void	put_array(const char *const *a)
{
	printf("{");
	for (int i = 0; a[i]; i++)
	{
		put_esc(a[i]);
		printf(", ");
	}
	printf("NULL}\n");
}

int	main(void)
{
	int	n = sizeof(g_tests) / sizeof(*g_tests);
	int	ok = 0;

	for (int i = 0; i < n; i++)
	{
		char	*input = strdup(g_tests[i].input);
		char	**got = ft_split(input);
		int		good = got != NULL;
		int		j;

		for (j = 0; good && g_tests[i].expected[j]; j++)
			good = got[j] && strcmp(got[j], g_tests[i].expected[j]) == 0;
		good = good && got[j] == NULL;
		ok += good;
		printf("%s test %2d: ft_split(", good ? "OK" : "KO", i + 1);
		put_esc(g_tests[i].input);
		printf(")\n");
		if (!good)
		{
			printf("   expected: ");
			put_array(g_tests[i].expected);
			printf("   got:      ");
			if (got)
				put_array((const char *const *)got);
			else
				printf("NULL\n");
		}
		for (j = 0; got && got[j]; j++)
			free(got[j]);
		free(got);
		free(input);
	}
	printf("\n%d/%d passed\n", ok, n);
	return (ok != n);
}
