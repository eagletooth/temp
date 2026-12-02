# Design and Analysis of Algorithms (DAA) — C11 Practice Solutions

A collection of 22 standalone, warning-free C11 implementations covering core Design and Analysis of Algorithms topics under `daa/`, paired with an automated verification suite in `tests/verify_all.py`.

## Prerequisites

- `gcc` with C11 support
- `python3` (for running the verification test suite)

## Compiling and Running an Individual Solution

Each solution compiles cleanly under strict C11 warning flags:

```bash
gcc -Wall -Wextra -Werror -std=c11 daa/<file>.c -o /tmp/sol && /tmp/sol
```

For example:

```bash
gcc -Wall -Wextra -Werror -std=c11 daa/01_shell_sort_knuth.c -o /tmp/sol && /tmp/sol
```

## Running the Full Test Suite

The automated test suite compiles all 22 C files into a temporary directory with `-Wall -Wextra -Werror -std=c11`, runs each binary, validates consistent output formatting, and checks every algorithm's expected output:

```bash
python3 tests/verify_all.py -v
```

## Solutions Index

| # | File | Topic |
|---|---|---|
| 01 | `daa/01_shell_sort_knuth.c` | Shell Sort (Knuth's Gap Sequence) |
| 02 | `daa/02_shell_sort_ordinary.c` | Shell Sort (Ordinary Gap Sequence) |
| 03 | `daa/03_heap_sort_max_asc.c` | Heap Sort (Max Heap -> Ascending Order) |
| 04 | `daa/04_heap_sort_min_desc.c` | Heap Sort (Min Heap -> Descending Order) |
| 05 | `daa/05_fractional_knapsack_cap50.c` | Fractional Knapsack (Greedy, Capacity = 50) |
| 06 | `daa/06_fractional_knapsack_cap60.c` | Fractional Knapsack (Greedy, Capacity = 60) |
| 07 | `daa/07_knapsack_01_greedy_cap60.c` | 0/1 Knapsack (Greedy by P/W Ratio, Capacity = 60) |
| 08 | `daa/08_knapsack_01_greedy_cap50.c` | 0/1 Knapsack (Greedy by P/W Ratio, Capacity = 50) |
| 09 | `daa/09_kruskal_mst_5v.c` | Kruskal's Minimum Cost Spanning Tree (5 Vertices) |
| 10 | `daa/10_kruskal_mst_7v.c` | Kruskal's Minimum Cost Spanning Tree (7 Vertices) |
| 11 | `daa/11_sum_of_subsets_30.c` | Sum of Subsets (Backtracking, Target = 30) |
| 12 | `daa/12_sum_of_subsets_27.c` | Sum of Subsets (Backtracking, Target = 27) |
| 13 | `daa/13_tsp_exact_vs_approx.c` | TSP (Exact vs Nearest Neighbour Approximation) |
| 14 | `daa/14_merge_sort_transactions.c` | Merge Sort (Divide-and-Conquer) |
| 15 | `daa/15_dijkstra_shortest_path.c` | Route Optimization (Dijkstra's Algorithm) |
| 16 | `daa/16_bellman_ford_shortest_path.c` | Route Optimization (Bellman-Ford Algorithm) |
| 17 | `daa/17_n_queens_4x4.c` | N-Queens Problem (4 x 4, Basic Backtracking) |
| 18 | `daa/18_n_queens_8x8.c` | N-Queens Problem (8 x 8, Basic Backtracking) |
| 19 | `daa/19_hamiltonian_cycles_4v_g1.c` | Hamiltonian Cycles (V = 4, E = 5, Diagonal A-C) |
| 20 | `daa/20_hamiltonian_cycles_4v_g2.c` | Hamiltonian Cycles (V = 4, E = 5, Diagonals A-C & B-D) |
| 21 | `daa/21_hamiltonian_cycles_5v.c` | Hamiltonian Cycles (V = 5, E = 6, Chord A-C) |
| 22 | `daa/22_tsp_5_cities_exact_vs_nn.c` | 5-City TSP (Exact vs Nearest Neighbour Approximation) |
