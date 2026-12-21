
## 2r-8hy5 (claude), 2026-12-21 00:32:20

# 140920A20 lower bound by string key (2r-8hy5)
Binary search over {Entry48* data, count} with (first,last), mid = first + (last-first)/2, compare = memcmp of min
length (cmov min) then (int)(len diff); r >= 0 -> last = mid else first = mid+1 (two cmovns). Original hoists both key
fields (data in r15, length in rbp) out of the loop; ours keeps pKey and reloads its data pointer (213 vs 214).
Hoisting both into locals gives 214 but a different prologue/register set. Tried the inverted test, a key copy.
