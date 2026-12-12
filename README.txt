EXAM RANK 02 - HARDEST EXERCISES
================================

01_ft_split           Count words first and malloc words+1 pointers; skip every
                      run of separators so you never create empty words.
02_ft_list_remove_if  Removing the head (or every node) must update *begin_list;
                      save next before free, and don't free data.
03_flood_fill         Bounds-check BEFORE reading tab[y][x], and compare to the
                      ORIGINAL char at begin (store it before filling).
04_sort_list          cmp returns 0 when OUT of order (i.e. swap when 0);
                      swap data, not nodes, and restart from the head.
05_ft_itoa            INT_MIN can't be negated in int: use a long; 0 needs a
                      length of 1, not 0.
06_fprime             "1" prints "1", not nothing; divide by the same factor
                      repeatedly before moving to the next.
07_rostring           Leading spaces before the first word; no trailing space
                      when the string has a single word.
08_ft_atoi_base       Uppercase A-F must work too; stop at the first digit that
                      is >= base.
09_epur_str           Print a space only BETWEEN words: emit it lazily before
                      the next word, never after the last one.
10_str_capitalizer    Lowercase everything else, keep the original spacing, and
                      a word starting with a digit gets no capital.
11_print_hex          "0" must print "0"; write your own atoi and recurse (n/16)
                      before printing n%16.
12_add_prime_sum      1 is not prime; 0, negatives and non-numbers print "0".
13_union              Dedup across BOTH strings, in first-appearance order: a
                      seen[256] table indexed by (unsigned char) does it.
14_reverse_bits       Shift the result left then OR in (octet & 1), 8 times;
                      don't confuse it with swap_bits (nibble swap).
21_ft_range           Size is abs(end - start) + 1, computed in a long; count
                      DOWN when start > end, and (0, 0) still returns [0].
