
## 2r-8osc (claude), 2026-12-23 22:26:40Z

Orders two records: those whose optional code (+184h, present flag +188h) is 'OSI' first, then those flagged at +8 with type 3 (+180h), then by type, then by name (+10h).
"a differs from b" returns a || !b for flags (or/xor, not setcc) and a >= b for the type. candidate.cpp has the logic. Left: the original has the name comparison four
times (no tail merging, `shr eax, 1Fh` in two, through cl in the other two) and both flags as ints with the second one's inverse worked out beside it. Tried: helpers
returning bool and int, three orders of the branches, asmclimb.
