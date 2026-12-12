/*
** Tester for reverse_bits. Tries all 256 bytes.
**   cc -Wall -Wextra -Werror main.c reverse_bits.c -o test && ./test
*/
#include <stdio.h>

unsigned char	reverse_bits(unsigned char octet);

static void	put_bits(unsigned char c)
{
	for (int i = 7; i >= 0; i--)
	{
		putchar('0' + ((c >> i) & 1));
		if (i == 4)
			printf("  ");
	}
}

int	main(void)
{
	const unsigned char	samples[][2] = {{0x26, 0x64}, {0x01, 0x80}, {0xFF, 0xFF},
		{0x00, 0x00}, {0x0F, 0xF0}, {0x41, 0x82}};
	int					ok = 0;
	int					total = 0;

	for (unsigned i = 0; i < sizeof(samples) / sizeof(*samples); i++, total++)
	{
		unsigned char	got = reverse_bits(samples[i][0]);
		int				good = got == samples[i][1];

		ok += good;
		printf("%s reverse_bits(0x%02X) -> 0x%02X\n", good ? "OK" : "KO",
			samples[i][0], samples[i][1]);
		if (!good)
			printf("   got 0x%02X\n", got);
	}
	/* bit i of the result must be bit 7 - i of the input, for every byte */
	for (int c = 0; c < 256; c++, total++)
	{
		unsigned char	got = reverse_bits((unsigned char)c);
		int				good = 1;

		for (int b = 0; b < 8; b++)
			good = good && ((got >> b) & 1) == ((c >> (7 - b)) & 1);
		ok += good;
		if (!good)
		{
			printf("KO reverse_bits(0x%02X)\n   input: ", c);
			put_bits((unsigned char)c);
			printf("\n   got:   ");
			put_bits(got);
			printf("\n");
		}
	}
	printf("\n%d/%d passed (samples + all 256 bytes)\n", ok, total);
	return (ok != total);
}
