
## 2r-8osc (claude), 2026-12-23 21:11:45Z

The quicksort template, 16-byte entries swapped field by field. candidate.cpp has every instruction; two things are left. The frame is 10h smaller, because the
heap step 0x140D180E0 has a fifth argument (the comparison) that all three calls here leave out: it needs an entry in ltcg_dropped_args.json (requested). And in a
swap the original loads the second field of the right entry before it stores the first field of the left one.

## 2r-8osc (claude), 2026-12-23 22:22:24Z

The quicksort template, 16-byte entries swapped field by field. candidate.cpp has every instruction; two things are left. The frame is 10h smaller, because the
heap step 0x140D180E0 has a fifth argument (the comparison) that all three calls here leave out: it needs an entry in ltcg_dropped_args.json (requested). And in a
swap the original loads the second field of the right entry before it stores the first field of the left one.
