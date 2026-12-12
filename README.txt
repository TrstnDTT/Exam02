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


WHAT TO LEARN FIRST
===================
Ranked by how much each one teaches that you reuse elsewhere. Learn a
"core" exercise well and the ones listed under it become variations.

1. 01_ft_split  -- the "word loop": skip separators, mark the start of a word,
   find its end. Plus malloc'ing an array of strings and NULL-terminating it.
   Makes easier: 09_epur_str, 07_rostring, 15_rev_wstr, 10_str_capitalizer
   (all of them are "walk the words, print them differently").

2. 08_ft_atoi_base  -- parsing digits from a string (sign, base, stop at the
   first invalid char). Every argv number exercise needs an atoi.
   Makes easier: 11_print_hex, 12_add_prime_sum, 06_fprime.

3. 05_ft_itoa  -- going the other way: count digits, use a long for INT_MIN,
   fill the buffer from the end. The recursive putnbr (print n/base, then
   n%base) is the same idea without malloc.
   Makes easier: 11_print_hex, 12_add_prime_sum (printing the result),
   21_ft_range (same "compute the size, then malloc exactly that").

4. Linked lists, in this order:
   17_ft_list_foreach   -- plain traversal: while (lst) { ...; lst = lst->next; }
   02_ft_list_remove_if -- pointer to pointer (t_list **), relinking, free.
   04_sort_list         -- bubble sort by swapping data, restart from head.
   Learn 16_sort_int_tab next to sort_list: same bubble sort on an array.

5. 13_union  -- the seen[256] table indexed by (unsigned char). Any "each
   char only once" / "is this char in the other string" problem uses it.
   Makes easier: 20_inter (same table, different condition).

6. 18_rot_13  -- character arithmetic ('a' + (c - 'a' + 13) % 26) and
   isupper/islower checks done by hand.
   Makes easier: 19_rotone, 10_str_capitalizer (case toggling).

7. 12_add_prime_sum / 06_fprime  -- the is_prime loop (i * i <= n) and
   dividing by a factor until it no longer divides. Learn one, the other
   is the same logic.

Standalone (nothing else builds on them, still worth one practice run):
   03_flood_fill    -- recursion on a 2D grid with bounds checks.
   14_reverse_bits  -- bit shifting and masking (also covers swap_bits and
                       print_bits from lower levels).
