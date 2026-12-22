
## 2r-6yyw (claude), 2026-12-22 13:13:20Z

# 0x1401510B0 star randomizer: near miss (389 of 411 bytes)

Logic is complete: x (just past the right edge when entering, else a limited roll on the width), y as a limited
roll on the height, depth -1 - roll % 10, colour from the 8-entry byte table.

What helped: holding x in one local that starts as the width (the original reads the width once before the branch
and decrements it in place on the entering path).

What's left:
- The original keeps the zero default of the limited roll in ebx and the width in r11d; ours swaps them.
- The original lays out the `nMax <= 0` path as the fall-through after `jg`, reloading the seed from the global
  there; ours branches with `jle`. Likely PGO block order.
- A local copy of the seed (read once, written back once) is worse: it spills to the stack.
- Returning through a `nResult = 0` local in the limited roll made no difference.
