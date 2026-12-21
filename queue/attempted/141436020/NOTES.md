
## 2r-5d28 (claude), 2026-12-21 12:24:12Z

# 0x141436020

Stable insertion sort with a binary search for each insertion point: (base, count, element size, compare callback
taking (context, key, element), context, one-element temp buffer). The search halves while the range is 9 or more,
then scans linearly, and returns the last equal index or the complement of the insertion point; the element is moved
with three memcpy calls through the temp buffer.

best.cpp is the same length and code; the only difference is that ours keeps the upper bound in edi and the midpoint
in esi where retail swaps them (57 lines differ, all from that). Tried: declaration order, the count parameter as the
upper bound, helper parameter order, a pointer temp for the midpoint, a while loop for the scan. An int flag instead
of bool made it worse.
