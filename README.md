*This project has been created as part of the 42 curriculum by yaelaaja  and melmaoua.*

# push_swap

## Description

push_swap sorts a list of unique integers using two stacks (`a` and `b`) and a
restricted instruction set (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`,
`rra`, `rrb`, `rrr`). The program prints on the standard output the shortest
sequence of operations it can find that leaves stack `a` sorted in ascending
order (smallest element on top) and stack `b` empty.

The program embeds four sorting strategies and can report a benchmark of the
run:

- `--simple` : baseline O(n^2) strategy
- `--medium` : chunk-based O(n√n) strategy
- `--complex` : radix-sort O(n log n) strategy
- `--adaptive` : selects one of the three above from the measured disorder
  (this is the default)
- `--bench` : after sorting, prints the benchmark on the standard error

The **disorder** of the input is the ratio of inverted pairs over all pairs:

```
disorder = mistakes / total_pairs
```

It is measured before the first operation and is exposed in `--bench` mode.

## Instructions

```sh
make            # builds ./push_swap
make clean      # removes object files
make fclean     # removes object files and the binary
make re         # full rebuild
```

Usage:

```sh
./push_swap 4 67 3 87 23
./push_swap --simple 5 4 3 2 1
./push_swap --bench "3 1 2" 5
./push_swap --adaptive 4 67 3 87 23 | ./checker_linux 4 67 3 87 23
```

Arguments may be given as separate numbers or as quoted space-separated
strings. Flags must come before the numbers. Every integer must be a valid
32-bit `int` and there must be no duplicates, otherwise `Error` is printed on
the standard error. With no argument the program prints nothing.

The benchmark (stderr) contains the disorder percentage with two decimals, the
strategy used with its complexity class, the total number of operations and
the count of every operation type, laid out exactly as in the subject:

```
[bench] disorder:  40.00%
[bench] strategy:  Adaptive / O(n√n)
[bench] total_ops:  9
[bench] sa:  0  sb:  0  ss:  0  pa:  2  pb:  2
[bench] ra:  4  rb:  0  rr:  0  rra:  1  rrb:  0  rrr:  0
```

The name printed is the requested strategy (`Simple`, `Medium`, `Complex` or
`Adaptive`); with `--adaptive` the complexity class is the one of the regime
actually selected from the disorder. Two spaces follow every colon, the
operation counters are separated by two spaces and split on two lines
(`sa sb ss pa pb`, then `ra rb rr rra rrb rrr`), exactly as in the subject.
Everything is written on the standard error, while the operations keep going to
the standard output, so both streams can be captured separately:

```sh
ARG="4 67 3 87 23"
./push_swap --bench --adaptive $ARG 2> bench.txt | ./checker_linux $ARG
cat bench.txt
```

A plain `>` only captures the operations (stdout); the metrics go to `2>`, as
in the subject.

## Algorithms

Ranks are normalized first (each value is replaced by its position in the
sorted order, `0 .. n-1`), so the algorithms never depend on the actual values.

### Simple - O(n^2)

Repeatedly find the element of rank `i` (starting from the smallest), rotate it
to the top using the shorter direction (`ra` or `rra`) and push it on `b`.
When `a` is empty, push everything back. Each extraction costs up to `n/2`
rotations, hence at most O(n^2) operations. It is the cheapest strategy when
the stack is almost sorted because almost every element is already near the
top.

### Medium - O(n√n)

Chunk sort: choose `sqrt(n)` chunks of `sqrt(n)` ranks each. Scan stack `a`
once per chunk and push on `b` every element whose rank belongs to the current
chunk, rotating the others. Then bring back the maximum of `b` each time using
the shorter rotation path. Pu
- `--bench` : after sorting, prints the benchmark on the standard error

The **disorder** of the input is the ratio of inverted pairs over all pairs:

```
disorder = mistakes / total_pairs
```

It is measured before the first operation and is exposed in `--bench` mode.

## Instructions

```shshing costs O(n√n) rotations in total and
popping costs O(n√n) as well, since the maximum of `b` is always inside
the last chunk region (size `sqrt(n)`). Space stays O(n).

### Complex - O(n log n)

LSD radix sort over the normalized ranks, one bit at a time (from least to most
significant). For bit `i`, every element of `a` is either rotated (bit = 1) or
pushed on `b` (bit = 0), then `b` is pushed back on `a`. Ranks need
`ceil(log2(n))` bits, so the number of operations is O(n log n). The
intermediate stack and the ranks are O(n) in space.

### Adaptive - custom strategy

The strategy is chosen from the measured disorder, following the thresholds of
the subject:

| disorder         | strategy | target complexity |
|------------------|----------|-------------------|
| `< 0.2`          | simple   | O(n^2)            |
| `0.2 <= d < 0.5` | medium   | O(n√n)            |
| `>= 0.5`         | complex  | O(n log n)        |

Rationale: a low disorder means few inversions, so the O(n^2) selection is
cheap in practice (elements sit close to the top). A medium disorder has enough
local structure for chunking to win over full radix passes. A high disorder is
the worst case for the simple strategy, so the guaranteed O(n log n) radi
### Measured performance (default adaptive strategy)

| strategy  | 100 numbers (avg / min-max) | 500 numbers (avg / min-max) |
|-----------|------------------------------|-----------------------------|
| simple    | 1505 / 1353-1739             | 32132 / 31105-32743         |
| medium    | 844 / 792-879                | 8294 / 8068-8431            |
| complex   | 1084                         | 6784                        |
| adaptive  | 944 / 832-1084               | 7525 / 6784-8328            |

The default (`--adaptive`) strategy always stays under the mandatory "pass"
target of the subject (100 numbers: < 2000, 500 numbers: < 12000) and rex sort
is selected. The comparisons are done on integers (`mistakes * 5 < pairs` for
0.2 and `mistakes * 2 < pairs` for 0.5) to avoid floating point.

For 2, 3, 4 and 5 elements dedicated routines are used (`sort_two`,
`sort_three`, `sort_five`) whatever the requested strategy; they are optimal in
the operation model (at most 2 operations for 3 elements, at most 12 for 5).

### Measured performance (default adaptive strategy)

| strategy  | 100 numbers (avg / min-max) | 500 numbers (avg / min-max) |
|-----------|------------------------------|-----------------------------|
| simple    | 1505 / 1353-1739             | 32132 / 31105-32743         |
| medium    | 844 / 792-879                | 8294 / 8068-8431            |
| complex   | 1084                         | 6784                        |
| adaptive  | 944 / 832-1084               | 7525 / 6784-8328            |

The default (`--adaptive`) strategy always stays under the mandatory "pass"
target of the subject (100 numbers: < 2000, 500 numbers: < 12000) and reaches
the "good" target for 100 numbers (< 1500). For 500 numbers it lands between
6784 operations (high disorder, complex regime) and about 8300 (medium
disorder, medium regime): at, or slightly above, the "good" mark (< 8000) and
well below the 12000 limit. Each forced strategy stays inside the complexity
class it claims; `--simple` is the O(n^2) baseline, hence the slowest by
design.

## Resources

- push_swap subject (42 common core, version 1.2)
- *The Art of Computer Programming*, D. Knuth, volume 3 (sorting)
- *Introduction to Algorithms*, T. Cormen et al. (complexity, radix sort)
- [Big-O cheat sheet](https://www.bigocheatsheet.com/)
- [Push_swap visualizer](https://github.com/o-reo/push_swap_visualizer) used to
  inspect the generated operation sequences

### AI usage

AI (an assistant integrated in the editor) was used to review the code against
the subject and the Norm, to point out Norm violations and functions exceeding
the limits, to refactor a few functions without changing their behaviour, and to
generate test scripts and randomized test inputs. The algorithm design and the
logic of the project were kept and validated by the learner; every suggested
change was reviewed and tested (checker, valgrind and performance runs).

## Contributions

This project is a group activity that must be completed by exactly 2 learners.
The repository copy currently tracks `yaelaaja` only; the second learner's
login and contributions must be added to this section (and to the first line)
before submission.

- `melmaoua`: parsing and error management, stack operations, simple .
- `yaelaaja`:medium /complex / adaptive strategies, benchmark mode, tests and documentation.
