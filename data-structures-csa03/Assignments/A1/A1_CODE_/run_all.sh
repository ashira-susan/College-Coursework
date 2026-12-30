#!/bin/sh
# Builds every program with gcc -Wall -Wextra and regenerates all outputs.
# Usage: ./run_all.sh      (needs gcc, make; valgrind for one Q3 report)
set -u
cd "$(dirname "$0")" || exit 1
CF="-std=c99 -O2 -Wall -Wextra"
LOG="$PWD/build_log.txt"
: > "$LOG"
cc() { echo "gcc $CF $*" >> "$LOG"; gcc $CF "$@" 2>> "$LOG" || { echo "BUILD FAILED: $*"; exit 1; }; }

( cd q1_mess_billing || exit 1
  mkdir -p outputs
  cc main.c mess.c -o mess
  cc bench.c mess.c -o bench
  cc gen.c -o gen
  cc reorder.c -o reorder
  ./gen
  ./mess mess.txt > outputs/t1_t3_run.txt
  ./mess mess.txt --layout > outputs/t4_layout.txt
  ./bench > outputs/t9_t11_bench.txt
  for t in empty missing_field qty_zero negative_rate long_name; do
    ./mess tests/$t.txt > outputs/t10_$t.txt
  done
  ./reorder > outputs/t12_reorder.txt ) || exit 1

( cd q2_token_queue || exit 1
  mkdir -p outputs
  for v in array list; do
    F=""; [ $v = list ] && F="-DUSE_LIST"
    cc $F driver.c queue_impl.c -o driver_$v
    cc $F axioms.c queue_impl.c -o axioms_$v
    cc $F bench.c queue_impl.c -o bench_$v
    cc $F memory.c queue_impl.c -o memory_$v
    ./driver_$v ops.txt > outputs/t9_$v.txt
    ./axioms_$v > outputs/t5_axioms_$v.txt
    ./bench_$v > outputs/t11_bench_$v.txt
    ./memory_$v > outputs/t12_memory_$v.txt
    ./driver_$v tests/empty.txt > outputs/t10_empty_$v.txt
    ./driver_$v tests/full.txt > outputs/t10_full_$v.txt
    ./driver_$v tests/wrap.txt > outputs/t10_wrap_$v.txt
    ./driver_$v tests/small.txt 1 > outputs/t10_cap1_$v.txt
    ./driver_$v tests/small.txt 2 > outputs/t10_cap2_$v.txt
  done ) || exit 1

( cd q3_undo_stack || exit 1
  mkdir -p outputs
  make -s clean; make editor > outputs/t4_make.txt 2>&1 || exit 1
  cc gen_edits.c -o gen_edits && ./gen_edits
  ./editor edits.txt > outputs/t9_array.txt
  gcc $CF -c bad.c -o bad.o > outputs/t3_bad_error.txt 2>&1
  gcc -std=c99 -g -Wall -Wextra -fsanitize=address main.c stack.c -o editor_asan
  ./editor_asan edits.txt > outputs/t10_asan_clean.txt 2>&1
  echo "exit status: $?" >> outputs/t10_asan_clean.txt
  gcc -std=c99 -g -Wall -Wextra -fsanitize=address -DSKIP_DESTROY main.c stack.c -o editor_leak
  ./editor_leak edits.txt > outputs/t10_asan_leak.txt 2>&1
  echo "exit status: $?" >> outputs/t10_asan_leak.txt
  if command -v valgrind >/dev/null; then
    gcc -std=c99 -g -Wall -Wextra main.c stack.c -o editor_vg
    valgrind --leak-check=full ./editor_vg edits.txt > /dev/null 2> outputs/t10_valgrind.txt
  fi
  cc growth.c stack.c -o growth_double
  cc -DGROW_FIXED=10 growth.c stack.c -o growth_ten
  { echo "POLICY REALLOCS COPIED_MODEL COPIED_ACTUAL TIME_ms"
    ./growth_double; ./growth_ten; } > outputs/t11_growth.txt
  cc main.c stack_list.c -o editor_list
  ./editor_list edits.txt > outputs/t12_list.txt
  if diff outputs/t9_array.txt outputs/t12_list.txt > outputs/t12_diff.txt; then
    echo "diff: no differences (exit status 0)" > outputs/t12_diff.txt
  fi ) || exit 1

( cd q4_smart_campus || exit 1
  mkdir -p outputs
  for p in types campus insert traverse graph_memory; do cc $p.c -o $p; done
  ./types > outputs/t1_t9_types.txt
  ./campus campus.txt > outputs/t2_t3_campus.txt
  ./insert > outputs/t10_insert.txt
  ./traverse > outputs/t11_traverse.txt
  ./graph_memory > outputs/t12_memory.txt ) || exit 1

( cd q5_arrays || exit 1
  mkdir -p outputs
  for p in ops1d seats address sparse shifts traverse2d sparse_bench; do cc $p.c -o $p; done
  ./ops1d > outputs/t1_ops.txt
  ./seats > outputs/t2_seats.txt
  ./address > outputs/t3_t9_address.txt
  ./sparse > outputs/t4_sparse.txt
  ./shifts > outputs/t10_shifts.txt
  ./traverse2d > outputs/t11_traverse.txt
  ./sparse_bench > outputs/t12_sparse.txt ) || exit 1

( cd q6_recursion || exit 1
  mkdir -p outputs
  for p in basics fib hanoi; do cc $p.c -o $p; done
  ./basics > outputs/t1_t12_basics.txt
  ./fib > outputs/t9_fib.txt
  ./hanoi > outputs/t10_hanoi.txt
  ./run_depth.sh > outputs/t11_depth.txt
  for o in O0 O2; do
    gcc -std=c99 -$o -Wall -Wextra -fstack-usage -c basics.c -o basics_$o.o
    mv basics_$o.su outputs/t7_stack_usage_$o.txt 2>/dev/null
    gcc -std=c99 -$o -Wall -Wextra -fstack-usage -c depth.c -o depth_$o.o
    mv depth_$o.su outputs/t7_stack_usage_depth_$o.txt 2>/dev/null
  done
  gcc -std=c99 -O0 -fstack-usage -c fib.c -o fib.o && mv fib.su outputs/t7_stack_usage_fib_O0.txt
  gcc -std=c99 -O0 -fstack-usage -c hanoi.c -o hanoi.o && mv hanoi.su outputs/t7_stack_usage_hanoi_O0.txt
  ) || exit 1

( cd q7_performance || exit 1
  mkdir -p outputs
  cc fragments.c -o fragments
  cc counts.c algos.c -o counts -lm
  cc timing.c algos.c -o timing
  cc compare.c algos.c -o compare
  ./fragments > outputs/t2_fragments.txt
  ./counts > outputs/t9_counts.txt
  ./timing > outputs/t3_t4_t10_t11_timing.txt
  gcc $CF -fstack-usage -c algos.c -o algos.o && mv algos.su outputs/t4_stack_usage.txt
  ./compare > outputs/t12_compare.txt ) || exit 1

echo "All programs built and run. Compiler messages (if any) are in build_log.txt"
