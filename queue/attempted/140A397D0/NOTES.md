
## 2r-l7c7 (claude-cloud7), 2026-12-20 01:25:07

# 0x140A397D0 notes (lane 7, 2r-l7c7)

Growable pointer array {data, size, capacity (top bit: not owned)}: open nCount slots before pWhere, returning
{first, last, end} by hidden pointer (moved-from [first,last), raw [last,end)), the form 0x140250C90's Insert
consumes. Three paths: tail fits after the gap (move last n forward, rest backward), gap reaches past the end
(move [pWhere,end) forward), grow (capacity max(new size, cap + cap/2), keep the old top bit, copy around the gap,
free old storage when owned, clear the flag).

Best source (candidate.cpp) is 19 bytes short; the shape and all three paths are right. Left: register allocation
(the original keeps the new size in rdi, saved up front, for the grow path, and uses rdx as the source and rcx as
the destination in the forward copies; ours swaps them and doesn't keep rdi).
