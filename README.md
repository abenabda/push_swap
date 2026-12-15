*This project has been created as part of the 42 curriculum by abenabda, ghtourham.*

## Description

Push_swap sorts distinct signed 32-bit integers using two stacks. It writes one
legal stack instruction per line to stdout. This `simple-medium` branch adds the
simple and medium strategies to the tools on `main`.

## Instructions

```
make
./push_swap --simple 4 2 3 1
./push_swap --medium --bench "4 2 3 1"
make test
make clean
make fclean
make re
```

A selector can appear before or after the integers, including within quoted
space-separated arguments. No arguments exits successfully without output.
Duplicates, invalid integers, out-of-range values, empty arguments, conflicting
selectors and selectors without integers produce `Error` on stderr and exit 1.
Repeated identical selectors are accepted. Sorted input emits no operations.

### Integration boundary

Only `--simple` and `--medium` are implemented here. With no selector, this branch
uses medium. `--complex` and `--adaptive` explicitly return `Error`: neither is
integrated on the supplied `main`. The separate `complex_algo_bench` branch is
unchanged. The complete subject requires all four strategies and adaptive as the
default; that integration remains work for the other strategy implementation.
This branch must not be presented as the complete mandatory project.

### Benchmark output

`--bench` sends the initial disorder (percentage, two decimals), actual strategy,
operation complexity, total operations, and all eleven individual counters to
stderr after sorting. Stdout remains the replayable instruction stream.
There are no global variables. Counters are stored in the sorting context;
the new strategies invoke the original operation wrappers through a counted
adapter. Combined operations are unused by these two strategies and have zero
counts. The original public wrapper signatures are preserved for other branches.

## Algorithms and complexity arguments

All bounds below count emitted Push_swap operations, as required by the subject.
Nodes receive distinct ranks 0 through n-1 by comparing their original values;
values never change. The initial disorder is computed before any moves using
wide counters. Rank assignment and disorder computation take O(n^2) C work but
emit no stack operations. The existing singly linked rotations and rank-position
scans also take C work beyond the operation model. We do not claim O(n*sqrt(n))
wall-clock running time.

### Simple: O(n^2) operations

Find the minimum remaining rank in A, rotate it to the top by the shorter
direction, and push it to B. Stop extracting if the remaining A is sorted.
The extracted minima are descending in B; pushing them back puts each next
smaller element above the already sorted A. At size m, extraction costs at most
floor(m/2) rotations and a push. Summing over m and including at most n return
pushes gives O(n^2) operations. Auxiliary space is O(1) beyond the O(n) nodes
shared between the two stacks; no rank array or extra nodes are allocated.

### Medium: O(n*sqrt(n)) operations

Use chunks of width w = ceil(sqrt(n)) consecutive ranks. Process chunks in
ascending rank order, rotating A past other values and pushing the current
chunk to B. Each chunk needs at most one traversal of the remaining A; there
are ceil(n/w) chunks. Distribution therefore costs at most n*ceil(n/w)
rotations plus n pushes.

Chunks form contiguous groups in B, ordered from highest at the top to lowest
at the bottom. Pull the greatest remaining rank to A using the shorter rotation
of B, then `pa`. A remains sorted as each next smaller rank is placed above it.
While removing a chunk, its remaining members form one circular contiguous
block of at most w nodes. B's head stays within that block or at its successor,
so the next maximum is reachable in at most w rotations (possibly through the
bottom). Once the chunk is exhausted, the head is at the next lower chunk.
Thus retrieval needs at most n*w rotations plus n pushes. Overall the operation
bound is n*ceil(n/w) + n*w + 2*n = O(n*sqrt(n)). Auxiliary space is O(1) beyond
the existing O(n) nodes.

Rotating B during distribution would invalidate this contiguous-chunk proof;
this implementation deliberately does not do that.

## Validation

`tests/test_sort.py` independently replays stdout and requires sorted A and empty
B. It exhausts all permutations of sizes 1 through 6 for both selectors; adds
seeded random, sorted, reverse, rotated, alternating and signed-limit cases;
checks errors and selector placement; and verifies benchmark counters, initial
disorder, formatting, and stream separation. Random performance measurements
use the same 100 inputs of size 100 and 500 for each strategy, with seeds
20261215 + input size. Every measured stream is also replayed.

Run `python3 tests/test_sort.py --report results.json` to save exact results.
The recorded 100-trial results (minimum / mean / maximum operation count) are:

| Strategy | 100 integers | 500 integers |
| --- | --- | --- |
| Simple | 1234 / 1468.80 / 1683 | 30033 / 32193.56 / 34989 |
| Medium | 754 / 810.94 / 864 | 7846 / 8074.40 / 8305 |

Medium passed the subject's minimum limits in all 200 random trials. Simple
passed all 100-number trials and no 500-number trials. The simple baseline
can exceed the subject's random-input performance targets;
medium is the performance-oriented implementation in this branch. No official
checker binary was included in the archive.

## Contributions

The original repository lists abenabda and ghtourham. Existing parsing, libft,
printf and stack-operation implementations are retained from `main`.
AI assistance (Codex) was used on this branch to implement the two sorting
strategies, their selector/benchmark integration, build files, independent tests
and this documentation. Both learners still need to review and understand the
implementation; this README does not claim a learner authored AI-generated code.

## Resources

The supplied Push_swap subject version 1.2, particularly VI.3.1 (operation-count
model), VI.3.2 (disorder), VI.3.3 (strategies), VI.5 (CLI and benchmark), and VI.6
(performance thresholds), is the specification. Algorithm references are classic
selection sort (repeated minimum extraction) and square-root decomposition
(consecutive rank chunks). The complete operation-bound arguments are above.
