
## 2r-m19c (claude), 2026-12-22 18:27:51Z

# 0x1409483E0: 4 bytes, the order of two argument moves

0x140946BB0's function for the next batch class (fields 0x28 further on), and the buffers' step also hands the picked items to the sorter at +0x1C0 of the
buffers (0x1409C78C0). With the two dropped arguments of 0x1409CA5E0 removed, one pair is left: `mov r8,rsi; mov rcx,rdi` in the original, the other way
round here, because ours was scheduled around the two extra setups. tools/stackargs.py's copy without the stack argument has the original's order but a frame
of 0x30, not 0x40: the original keeps the fifth slot and nothing else in the function needs one. Eighty pairs of values for the two arguments, the
helper's forms and 900 rewrites do not move it. A tool step that takes the order from the copy and the frame from the full call would settle it.
