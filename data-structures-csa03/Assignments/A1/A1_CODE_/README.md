# CSA0307 Data Structures - Assignment 1 (CO1)

Unit I: Basics, ADT, Arrays, Recursion and Performance Analysis

Student: ASHIRA BRIDGET SUSAN S (192524316), AI & Data Science, 2026-2027
Faculty: Dr. Jeena R

## Environment

- Compiler: gcc 13.3.0
- Operating system: Ubuntu 24.04.5 LTS
- Flags: `-std=c99 -O2 -Wall -Wextra` (recursion depth test also uses `-O0`)
- Optional: valgrind (Q3 leak report), Python 3 with matplotlib and Pillow (figures)

## Compile and run

Build everything and regenerate every output:

```sh
./run_all.sh
```

Timings depend on the machine and change between runs. Rerunning overwrites `outputs/`,
so the numbers may then differ from those in the report. Segmentation-fault messages
from the Q6 depth test are expected.

To build one question by hand:

```sh
cd q1_mess_billing && gcc -std=c99 -O2 -Wall -Wextra main.c mess.c -o mess && ./mess mess.txt
cd q2_token_queue  && gcc -std=c99 -O2 -Wall -Wextra driver.c queue_impl.c -o driver && ./driver ops.txt
                      # add -DUSE_LIST for the linked-list queue
cd q3_undo_stack   && make && ./editor edits.txt
cd q4_smart_campus && gcc -std=c99 -O2 -Wall -Wextra campus.c -o campus && ./campus campus.txt
cd q5_arrays       && gcc -std=c99 -O2 -Wall -Wextra sparse.c -o sparse && ./sparse grid.txt
cd q6_recursion    && gcc -std=c99 -O2 -Wall -Wextra fib.c -o fib && ./fib        # or ./fib 10 20
cd q7_performance  && gcc -std=c99 -O2 -Wall -Wextra compare.c algos.c -o compare && ./compare
```

`q3_undo_stack/bad.c` is meant to fail to compile (opaque type).

## File list

- **q1_mess_billing/**: bench.c, gen.c, main.c, mess.c, mess.h, mess.txt, mess_10.txt, mess_1000.txt, mess_10000.txt, reorder.c; `outputs/`, `tests/`
- **q2_token_queue/**: axioms.c, bench.c, driver.c, memory.c, ops.txt, queue.h, queue_array.c, queue_impl.c, queue_list.c, queue_spec.txt; `outputs/`, `tests/`
- **q3_undo_stack/**: Makefile, bad.c, edits.txt, gen_edits.c, growth.c, main.c, stack.c, stack.h, stack_list.c, stack_stats.h; `outputs/`
- **q4_smart_campus/**: campus.c, campus.txt, graph_memory.c, insert.c, traverse.c, types.c; `outputs/`
- **q5_arrays/**: address.c, grid.txt, ops1d.c, seats.c, seats.txt, shifts.c, sparse.c, sparse.h, sparse_bench.c, traverse2d.c, waiting.txt; `outputs/`
- **q6_recursion/**: basics.c, depth.c, fib.c, hanoi.c, run_depth.sh, tests.txt; `outputs/`
- **q7_performance/**: algos.c, algos.h, compare.c, counts.c, fragments.c, input.h, timing.c; `outputs/`
- **common_timer.h**: shared timing helper
- **figures/**: diagrams, plots and `out_*.png` output figures (drawn from the captured
  text in `outputs/`; they are not desktop screenshots)
- **tools/make_figures.py**: recreates the figures (`python3 tools/make_figures.py`)

Files in `outputs/` are named by task number, for example `t9_array.txt`.

## Sample output

Q1, student bills:

```
ID     NAME           TOTAL
101    Anu           195.00
102    Bharath       170.00
103    Chitra         85.00
104    Dev           250.00
105    Esha           60.00
106    Farah          60.00
Highest bill: Dev (104) Rs 250.00
```

Q2, the 11-operation script (capacity 5):

```
OP         RESULT     FRONT REAR SIZE
ENQ_101    ok             0    0    1
ENQ_102    ok             0    1    2
ENQ_103    ok             0    2    3
ENQ_104    ok             0    3    4
ENQ_105    ok             0    4    5
ENQ_106    FULL           0    4    5
DEQ        101            1    4    4
DEQ        102            2    4    3
ENQ_106    ok             2    0    4
ENQ_107    ok             2    1    5
DEQ        103            3    1    4
```

Q7, three look-up strategies (50,000 records, 20,000 look-ups):

```
STRATEGY              SORT_ms  LOOKUP_ms   TOTAL_ms  FOUND
linear_each_time         0.00     178.26     178.26  20000
insertion+binary       296.01       1.98     297.99  20000
qsort+binary             6.16       1.97       8.12  20000
```
