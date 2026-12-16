*This project has been created as part of the 42 curriculum by abenabda, ghtourham.*

# push_swap

## Description

`push_swap` prints instructions that sort distinct integers using two stacks.
The first argument starts at the top of A. B starts empty. After executing
the instructions, A should have the smallest value on top and B should be
empty again. The goal is to do this in as few moves as possible.

## Instructions

Run these commands from the project root in a Unix shell or MSYS2 with
`cc`, `make` and `ar` installed. The Makefile builds the included libft.

```sh
make
./push_swap 2 1 3
./push_swap --simple "5 4 3 2 1"
./push_swap --medium 4 67 3 87 23
./push_swap --complex -8 12 0 -4 7
./push_swap --adaptive --bench 4 67 3 87 23
```

The first example prints just `sa`. Swapping the first two numbers gives
`1 2 3`. Already sorted input and an empty command line produce no moves.
Use distinct signed 32-bit integers, with spaces between values. Invalid
numbers, duplicates, empty arguments, unknown flags, repeated flags and
multiple strategy selectors produce `Error` on standard error.

Use `make clean` to remove object files, `make fclean` to also remove the
program and library, or `make re` to rebuild from scratch.

### Benchmark mode

Add `--bench` to any strategy. Standard output contains one move per line.
Standard error reports the initial disorder, strategy, operation bound,
total moves and counts for all eleven instructions. Combined moves such
as `rr` count once.

```sh
./push_swap --bench 4 67 3 87 23 > moves.txt 2> bench.txt
wc -l < moves.txt
cat bench.txt
```

The line count should equal `total_ops`. If you have the 42 Linux checker,
you can also run `./checker_linux 4 67 3 87 23 < moves.txt` on Linux.

### Bonus checker

`make bonus` builds `checker`. Use the same numbers in the same order for
both programs. Pass any strategy and benchmark flags to `push_swap` only.

```sh
make all bonus
./push_swap --bench 4 67 3 87 23 | ./checker 4 67 3 87 23
./checker 4 67 3 87 23 < moves.txt
printf 'sa\n' | ./checker 2 1 3
```

The checker uses the bonus version of `get_next_line` to read one move
per line from standard input. It applies the moves silently. At end of
input it prints `OK` if A is sorted and B is empty, or `KO` otherwise.
An invalid argument, unknown move or missing newline produces `Error`
on standard error. With no arguments the checker exits silently.

## Contributions

This project was completed by two learners working together.

| Learner | Contributions |
| --- | --- |
| **abenabda** | Argument parsing and error handling, the eleven stack operations (`sa` to `rrr`), and the **Complex** algorithm (binary radix sort). |
| **ghtourham** | The **Simple** algorithm (minimum extraction), the **Medium** algorithm (chunk-based sorting) and the `--bench` benchmark mode. |

Both learners reviewed each other's code and can explain every part of it,
including the algorithms they did not write.

## How the strategies work

Before the first move, the program counts pairs where a larger number
appears before a smaller one. Disorder is that count divided by the number
of pairs, or zero for a single value. For `4 67 3 87 23`, four of ten pairs
are out of order, so the default strategy selects Medium at **40.00%**.

Each node's `index` is its rank, the number of values smaller than it.
The same example has ranks `1 3 0 4 2`. Ranks let all three methods handle
negative values and large gaps without changing the original integers.
All strategies share a base case for up to five values. With four or five
values, move the smallest values to B until three remain, sort those in
at most two moves, then restore B. Each extraction needs at most two
rotations and two pushes including the return trip. This gives a maximum
of six moves for four values and ten for five. The benchmark still reports
the selected strategy and its general complexity.

### Adaptive selection

`--adaptive` is the default. The subject sets the following thresholds.
The program compares the original fraction before rounding it for display.

| Initial disorder | Method | Upper bound in moves |
| --- | --- | --- |
| Below 20% | Simple | O(n²) |
| 20% to below 50% | Medium | O(n√n) |
| 50% or more | Complex | O(n log n) |

**Simple** uses minimum extraction. Rotate A in the shorter direction to
bring its minimum to the top, then push it to B. Stop early if A is
sorted, which helps when few pairs are out of order. Sort the last three
values if needed, then push everything back. The smallest value returns
last and ends up on top. Each extraction takes at most half a turn of A
and a push. Summing over the shrinking stack gives O(n²) moves.

Even a nearly sorted input can put consecutive ranks far apart. Before
extracting, Simple estimates the rotations by walking A as a circle and
skipping ranks that would already be on B. The estimate uses the shorter
direction for each rank and stops as soon as it exceeds 8n rotations.

Above that threshold, Simple first groups ranks by their five highest
bits using the same stable passes as Complex. For 500 values this puts
ranks 0–15 together, then 16–31, and so on. Minimum extraction now works
within each group. Five passes usually cost about 7.5n moves, so the 8n
threshold avoids paying for them on easy inputs. They add at most 10n
moves, and the number of groups stays fixed at up to 32. The overall
upper bound remains O(n²).

**Medium** processes chunks of twice the integer square root of n ranks.
A sweep of A pushes the current chunk to B and rotates past larger ranks.
Within each chunk, the lower half goes to the bottom of B with `rb` and the
upper half stays on top. Bring the largest remaining rank to the top of B
by the shorter route and push it to A. This avoids searching the entire
stack by rotation for every value. There are O(√n) sweeps of at most n
moves each, plus at most n extra `rb` moves. Each chunk wraps around the
ends of B, so removing its values costs O(√n) rotations per value.

**Complex** uses binary radix sort. Starting at the lowest bit of each
rank, push zeros to B and rotate ones in A. Push the zeros back to A.
The two pushes reverse their order twice, preserving the order established
by earlier passes. Each pass costs at most 2n moves. Ranks from 0 to n − 1
need at most ⌈log₂ n⌉ bits, so the bound holds even for reversed input.

These bounds count printed instructions. Comparing pairs and assigning
ranks take O(n²) CPU time before sorting, and a linked-list rotation can
traverse several nodes. All methods reuse the same n nodes, with O(n)
total stack storage and O(1) additional sorting space.

## Resources

- 42 Push_swap subject, version 1.2, sections VI through VIII.
- NIST Dictionary of Algorithms and Data Structures on
  [selection sort](https://xlinux.nist.gov/dads/HTML/selectionSort.html),
  [bucket sort](https://xlinux.nist.gov/dads/HTML/bucketsort.html) and
  [radix sort](https://xlinux.nist.gov/dads/HTML/radixsort.html).

### How AI was used

- AI assisted with code review, cleanup and test cases for small inputs,
  reversed input, negative numbers, integer boundaries and invalid arguments.
- An AI assistant ran [Push-Swap-Tester](https://github.com/gemartin99/Push-Swap-Tester),
  checked benchmark counts and tested all permutations up to six values.
- The assistant extended the shared base case to five values and added the
  rotation estimate and optional rank grouping to Simple. It also adapted
  the radix routine so grouping can start at a higher bit.
