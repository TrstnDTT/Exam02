/*
** Tester for ft_atoi_base.
**   cc -Wall -Wextra -Werror main.c ft_atoi_base.c -o test && ./test
*/
#include <stdio.h>

int	ft_atoi_base(const char *str, int str_base);

typedef struct s_test
{
	const char	*str;
	int			base;
	int			expected;
	const char	*why;
}	t_test;

static const t_test	g_tests[] = {
	{"ff", 16, 255, ""},
	{"FF", 16, 255, "uppercase"},
	{"7fFF", 16, 32767, "mixed case"},
	{"-ff", 16, -255, ""},
	{"-101", 2, -5, ""},
	{"1010", 2, 10, ""},
	{"0", 2, 0, ""},
	{"777", 8, 511, ""},
	{"123", 10, 123, ""},
	{"aA", 11, 120, "a and A are both 10"},
	{"7fffffff", 16, 2147483647, "INT_MAX"},
	{"-80000000", 16, -2147483647 - 1, "INT_MIN"},
	{"12", 2, 1, "stops at '2'"},
	{"19", 9, 1, "stops at '9'"},
	{"g", 16, 0, "'g' is not a digit"},
	{"z", 16, 0, ""},
	{"-", 10, 0, "only a sign"},
	{"--1", 10, 0, "stops at the second '-'"},
	{"-0", 10, 0, ""},
	{"+5", 10, 0, "no '+' sign"},
	{" 5", 10, 0, "no whitespace skipping"},
	{"", 10, 0, "empty string"},
	{"10", 1, 0, "invalid base"},
	{"10", 0, 0, "invalid base"},
	{"10", 17, 0, "invalid base"},
	{"10", -16, 0, "invalid base"},
};

int	main(void)
{
	int	n = sizeof(g_tests) / sizeof(*g_tests);
	int	ok = 0;

	for (int i = 0; i < n; i++)
	{
		const t_test	*t = &g_tests[i];
		int				got = ft_atoi_base(t->str, t->base);
		int				good = got == t->expected;

		ok += good;
		printf("%s test %2d: ft_atoi_base(\"%s\", %d)", good ? "OK" : "KO",
			i + 1, t->str, t->base);
		if (*t->why)
			printf("  [%s]", t->why);
		printf("\n");
		if (!good)
			printf("   expected: %d\n   got:      %d\n", t->expected, got);
	}
	printf("\n%d/%d passed\n", ok, n);
	return (ok != n);
}
