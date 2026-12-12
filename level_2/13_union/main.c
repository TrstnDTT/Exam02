/*
** Tester for union. Your union.c has its own main, so this is a separate program
** that runs your binary and compares what it prints.
**
**   cc -Wall -Wextra -Werror union.c -o union
**   cc -Wall -Wextra -Werror main.c -o tester
**   ./tester            (or ./tester path/to/union)
**
** Output is shown like cat -e, with tabs shown as ^I.
*/
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define DEFAULT_BIN "./union"

typedef struct s_test
{
	const char	*args[8];
	const char	*expected;
}	t_test;

static const t_test	g_tests[] = {
	{{"zpadinton", "paqefwtdjetyiytjneytjoeyjnejeyj", NULL}, "zpadintoqefwjy\n"},
	{{"ddf6vewg64f", "gtwthgdwthdwfteewhrtag6h4ffdhsd", NULL}, "df6vewg4thras\n"},
	{{"rien", "cette phrase ne cache rien", NULL}, "rienct phas\n"},
	{{"abc", "cba", NULL}, "abc\n"},
	{{"aaa", "aaa", NULL}, "a\n"},
	{{"a", "", NULL}, "a\n"},
	{{"", "b", NULL}, "b\n"},
	{{"he llo", " wo", NULL}, "he low\n"},
	{{"", "", NULL}, "\n"},
	{{NULL}, "\n"},
	{{"rien", NULL}, "\n"},
	{{"a", "b", "c", NULL}, "\n"},
};

static void	put_esc(const char *s)
{
	for (; *s; s++)
	{
		if (*s == '\n')
			printf("$\n");
		else if (*s == '\t')
			printf("^I");
		else
			putchar(*s);
	}
}

static void	put_cmd(const char *bin, const char *const *args)
{
	printf("%s", bin);
	for (int i = 0; args[i]; i++)
	{
		printf(" \"");
		put_esc(args[i]);
		printf("\"");
	}
	printf("\n");
}

/* Runs bin with args, stores its stdout in out. Returns the waitpid status. */
static int	run(const char *bin, const char *const *args, char *out, size_t cap)
{
	char	*argv[16];
	int		fd[2];
	int		status;
	size_t	len = 0;
	ssize_t	n;
	pid_t	pid;
	int		i;

	argv[0] = (char *)bin;
	for (i = 0; args[i]; i++)
		argv[i + 1] = (char *)args[i];
	argv[i + 1] = NULL;
	if (pipe(fd) == -1)
		return (perror("pipe"), -1);
	pid = fork();
	if (pid == -1)
		return (perror("fork"), -1);
	if (pid == 0)
	{
		dup2(fd[1], 1);
		close(fd[0]);
		close(fd[1]);
		alarm(5); /* the timer survives execv: kills infinite loops */
		execv(bin, argv);
		perror(bin);
		_exit(127);
	}
	close(fd[1]);
	while (len < cap - 1 && (n = read(fd[0], out + len, cap - 1 - len)) > 0)
		len += n;
	out[len] = '\0';
	close(fd[0]);
	waitpid(pid, &status, 0);
	return (status);
}

int	main(int ac, char **av)
{
	const char	*bin = ac > 1 ? av[1] : DEFAULT_BIN;
	char		out[4096];
	int			n = sizeof(g_tests) / sizeof(*g_tests);
	int			ok = 0;

	if (access(bin, X_OK) != 0)
	{
		fprintf(stderr, "%s: not found or not executable, compile it first\n", bin);
		return (2);
	}
	for (int i = 0; i < n; i++)
	{
		int	st = run(bin, g_tests[i].args, out, sizeof(out));
		int	good = st != -1 && WIFEXITED(st) && strcmp(out, g_tests[i].expected) == 0;

		ok += good;
		printf("%s test %2d: ", good ? "OK" : "KO", i + 1);
		put_cmd(bin, g_tests[i].args);
		if (good)
			continue ;
		if (st != -1 && WIFSIGNALED(st))
			printf("   %s\n", WTERMSIG(st) == SIGALRM ? "timed out (5s)"
				: strsignal(WTERMSIG(st)));
		printf("   expected (cat -e):\n");
		put_esc(g_tests[i].expected);
		printf("   got (cat -e):\n");
		put_esc(out);
		if (!*out || out[strlen(out) - 1] != '\n')
			printf("<no newline at end>\n");
	}
	printf("\n%d/%d passed\n", ok, n);
	return (ok != n);
}
