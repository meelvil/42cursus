*This project has been created as part of the 42 curriculum by edolemai, mbou-ani.*

# Push_swap

## Description

**Push_swap** is an algorithm project from the 42 curriculum. The program receives a list of integers (stack **a**) and prints the shortest list of operations it can find to sort them in ascending order, using a second, initially empty stack **b** and a limited set of 11 operations.

The goal of the project is to experience algorithmic complexity in a concrete way: the cost of a strategy is measured in **number of push_swap operations**, not in CPU time.

The `push_swap` binary embeds **four strategies**:

| Strategy | Technique | Cost in operations |
|---|---|---|
| Simple | Selection sort (min extraction) | O(n²) |
| Medium | Chunk sort (√n chunks) | O(n√n) |
| Complex | Binary LSD radix sort | O(n log n) |
| Adaptive (default) | Chooses one of the above from the measured disorder | depends on the regime |

**Large inputs in the low-disorder regime:** above 100 values and from 0.05
disorder, selection sort can exceed the benchmark limits (over 18,000 operations
for 500 values at 0.19). The adaptive strategy then uses the radix sort, whose
O(n log n) cost stays within the O(n²) bound required for this regime.

A bonus program, `checker`, reads a list of operations and tells whether they really sort the stack.

## Instructions

### Compilation

```bash
make          # builds push_swap
make bonus    # builds checker
make clean    # removes object files
make fclean   # removes object files and binaries
make re       # rebuilds everything
```

The project is compiled with `cc -Wall -Wextra -Werror`. Our own `ft_printf` is compiled from its sources (`src/ft_*.c`), no external library is needed.

### Running push_swap

```bash
./push_swap 2 1 3 6 5 8
./push_swap "4 67 3" 87 23        # numbers can also be grouped in one argument
```

The first number is the top of stack a. Operations are printed on **stdout**, one per line.

Optional flags (they can be placed anywhere in the arguments):

| Flag | Effect |
|---|---|
| `--simple` | Forces the O(n²) strategy |
| `--medium` | Forces the O(n√n) strategy |
| `--complex` | Forces the O(n log n) strategy |
| `--adaptive` | Chooses the strategy from the disorder (default) |
| `--bench` | Prints metrics on **stderr** after sorting |

Only one strategy flag may be given, and `--bench` only once.

### Benchmark mode

`--bench` does not change what is printed on stdout: the operations are still printed there, and the metrics go to **stderr**, so both streams can be separated:

```bash
ARG="4 67 3 87 23"
./push_swap --bench $ARG 2> bench.txt | ./checker $ARG
OK
cat bench.txt
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 9
[bench] sa: 0 sb: 0 ss: 0 pa: 2 pb: 2
[bench] ra: 4 rb: 0 rr: 0 rra: 1 rrb: 0 rrr: 0
```

### Checker (bonus)

```bash
make bonus
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker $ARG
OK
```

The checker reads one operation per line on stdin until end of input (`Ctrl+D` when typing by hand), applies them, then prints `OK` if stack a is sorted and stack b is empty, `KO` otherwise.

### Error handling

Both programs print `Error` followed by `\n` on **stderr** when:

- an argument is not an integer (`1 a 3`, `+`, `1-2`), or is empty / only spaces (`""`, `"   "`);
- a value is outside the `int` range;
- a value appears twice;
- a flag is unknown, two strategy flags are given, or `--bench` is repeated (push_swap);
- any flag is given to the checker;
- the checker reads an operation that does not exist or is badly formatted.

Without arguments, both programs print nothing. An already sorted list produces no operation. The stacks are fixed-size arrays, so the input is limited to **4096 integers**.

## Algorithms

### Ranking (preprocessing)

The medium and complex strategies first replace each value by its **rank** (number of smaller values), so the stack contains exactly `0 … n-1`:

```text
Original:  42  -5  100  12
Ranked:     2   0    3   1
```

Ranks make the algorithms independent of the sign and size of the values, and give radix sort small non-negative numbers with only ⌈log₂ n⌉ bits. Ranking costs O(n²) comparisons but **zero operations**.

### Disorder metric

Before any move, the program computes the disorder as required by the subject: among all pairs `(i, j)` with `i < j`, the proportion of pairs where `a[i] > a[j]`.

```text
disorder = inverted pairs / total pairs
```

`0` means already sorted, `1` means sorted in reverse. It costs O(n²) comparisons and zero operations.

### 1. Simple: selection sort, O(n²)

File: `algos/bubble_sort.c` (the file name is historical; the algorithm is a selection sort).

1. Find the position of the minimum in a.
2. Bring it to the top with the shorter direction (`ra` or `rra`).
3. Push it to b with `pb`.
4. Stop as soon as a is sorted, then push everything back with `pa`.

**Cost:** each extraction needs at most n/2 rotations plus one `pb`, and there are at most n extractions, then at most n `pa`: at most n·(n/2 + 1) + n operations, so **O(n²)**. Because the loop stops as soon as a is sorted, an almost sorted input costs much less.

### 2. Medium: chunk sort, O(n√n)

File: `algos/chunk_sort.c`.

**Phase 1, distribution.** The ranks are split into k = ⌈√n⌉ chunks of about √n values. For each chunk, a is scanned once: values of the current chunk are pushed to b (`pb`), the others are rotated (`ra`).

**Phase 2, reconstruction.** The maximum rank still in b is brought to the top with the shorter direction (`rb` or `rrb`) and pushed back with `pa`, then the next maximum, and so on. Taking the values from largest to smallest leaves a sorted in ascending order.

**Cost:** phase 1 makes k passes of at most n operations, so at most n·√n operations. In phase 2, the chunks are stacked in b from highest (top) to lowest (bottom), so the current maximum is always within about one chunk (≈ √n positions) of the top or bottom: at most ≈ √n rotations per value, so n·√n operations. Total: **O(n√n)**.

### 3. Complex: binary LSD radix sort, O(n log n)

File: `algos/radix_sort.c`.

After ranking, values are `0 … n-1` and fit on b = ⌈log₂ n⌉ bits. For each bit, from the least significant one:

1. Scan the n elements of a: if the current bit is `1`, `ra`; if it is `0`, `pb`.
2. Push everything back with `pa`.

Each pass is stable, so after the last bit the stack is sorted.

**Cost:** each pass costs at most 2n operations (n `ra`/`pb` plus at most n `pa`), and there are ⌈log₂ n⌉ passes: at most 2n·⌈log₂ n⌉ operations, so **O(n log n)**. For 500 values this gives 9 passes and always 6784 operations.

### 4. Adaptive (default)

File: `checks/flags.c` (`is_known_model`) and `algos/dispatcher.c`.

The adaptive strategy measures the disorder once, before any move, and uses it to choose the internal method:

| Disorder | Internal method | Cost |
|---|---|---|
| `< 0.2` | Selection sort | O(n²) |
| `0.2 ≤ d < 0.5` | Chunk sort | O(n√n) |
| `≥ 0.5` | Radix sort | O(n log n) |

**Why these thresholds:**

- **Below 0.2**, fewer than one pair in five is inverted: the input is almost sorted. Most minimums are already close to the top, and the selection sort stops as soon as a is sorted, so it needs few operations even though its worst case is O(n²).
- **Between 0.2 and 0.5**, the input is partly sorted. Chunk sort only has to separate value ranges, and on our tests it is the best of our methods for 100 values (about 850 operations against 1084 for radix).
- **From 0.5**, the input is as messy as a random list, or worse. Radix sort guarantees O(n log n) whatever the order (6784 operations for 500 values), which is the best bound we have for large inputs.

A random list has a disorder close to 0.5, so it can fall on either side of the last threshold.

**Time and space bounds (push_swap model):**

| Regime | Operations (time) | Extra memory (space) |
|---|---|---|
| `d < 0.2` | O(n²) | O(1) besides the two stacks |
| `0.2 ≤ d < 0.5` | O(n√n) | O(1) besides the two stacks |
| `d ≥ 0.5` | O(n log n) | O(1) besides the two stacks |

All strategies work only inside the two stacks a and b (O(n) memory, fixed arrays of 4096 integers); ranking reuses stack b as a temporary buffer. The disorder and ranking computations add O(n²) comparisons but no operation.

### Measured results

Averages (and maximum) over 30 random inputs, all checked `OK` with the checker:

| Input | Adaptive | Simple | Medium | Complex |
|---|---|---|---|---|
| 100 values | ≈ 940 (max 1084) | ≈ 1460 | ≈ 850 | 1084 |
| 500 values | ≈ 8240 (max ≈ 8600) | ≈ 32 400 | ≈ 8450 | 6784 |

On random inputs the disorder is usually just below 0.5, so the adaptive strategy most often uses the chunk sort.

## Technical choices

- **Stacks** are two static arrays of 4096 integers in a `t_stacks` structure: no `malloc`, so push_swap cannot leak memory. Index 0 is the top of a stack.
- **Operations** (`actions/`) update the stacks and, through `put_op`, increment a counter per operation type and print the operation name. The counters are used by `--bench`.
- **Outputs:** operations go to stdout with our `ft_printf`; `Error` and the bench lines are written to stderr with `write(2, ...)`.
- **Checker** reads stdin with our `get_next_line`. After an invalid instruction, `get_next_line(-1)` frees its internal buffer before exiting.

## Project structure

```text
Push_swap/
├── actions/
│   ├── pushstacks.c            pa, pb
│   ├── revrotastacks.c         rra, rrb, rrr
│   ├── rotastacks.c            ra, rb, rr
│   ├── swapstacks.c            sa, sb, ss
│   └── utils.c                 shifts, ft_strcmp, operation counters
├── algos/
│   ├── bubble_sort.c           simple strategy (selection sort)
│   ├── chunk_sort.c            medium strategy
│   ├── radix_sort.c            complex strategy
│   ├── dispatcher.c            runs the selected strategy
│   ├── rank_replace.c          ranking
│   └── sort_three_five.c       small sorts (5 values or fewer)
├── checks/
│   ├── bench.c                 --bench output
│   ├── checker_instructions_bonus.c  operations read by the checker (bonus)
│   ├── disorder.c              disorder metric
│   ├── flags.c                 flags and adaptive selection
│   └── stacks.c                argument parsing and validation
├── includes/
│   ├── ft_printf.h
│   ├── get_next_line_bonus.h
│   └── push_swap.h
├── src/
│   ├── main.c                  push_swap
│   ├── main_checker_bonus.c    checker (bonus)
│   ├── errors.c
│   ├── ft_printf.c, ft_put*.c  our ft_printf
│   └── get_next_line*_bonus.c  our get_next_line (bonus)
├── Makefile
└── README.md
```

## Contributions

- **edolemai:** stack operations (`pa`/`pb`, `ra`/`rb`/`rr`, `rra`/`rrb`/`rrr`), simple strategy, chunk sort (medium strategy), checker (bonus), `ft_printf` integration, README.
- **mbou-ani:** argument parsing and error handling, disorder metric, flag handling and adaptive selection, radix sort (complex strategy), operation counters and benchmark mode.

Both of us reviewed and tested every strategy and can explain all parts of the code.

## Resources

- 42 Push_swap subject (version 1.2)
- [Selection sort – Wikipedia](https://en.wikipedia.org/wiki/Selection_sort)
- [Radix sort – Wikipedia](https://en.wikipedia.org/wiki/Radix_sort)
- [Bucket sort – Wikipedia](https://en.wikipedia.org/wiki/Bucket_sort) (idea behind chunk sort)
- [Inversion (discrete mathematics) – Wikipedia](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)) (disorder metric)
- [Big O notation – Wikipedia](https://en.wikipedia.org/wiki/Big_O_notation)
- [Standard streams – Wikipedia](https://en.wikipedia.org/wiki/Standard_streams) (stdout / stderr)
- [C reference – cppreference](https://en.cppreference.com/w/c)

### AI usage

We used AI tools as an assistant, and we checked, tested and understood every change before keeping it.

- **Learning:** explanations of sorting algorithms and of complexity measured in operations.
- **Debugging:** finding implementation issues in the sorting functions.
- **Documentation:** help writing this README.

The design of the algorithms and the final decisions are ours.
