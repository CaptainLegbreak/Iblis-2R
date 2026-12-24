
## 2r-q7hd (claude-cloud), 2026-12-19 23:46:07

# 0x140DB0D70 notes (lane 2r-q7hd)

Logic is fully decoded and candidate.cpp computes the same thing (power-of-two step search, stores step, shift
and 15*step at +0x28/+0x26/+0x24; counts under 6 store shift 15 and zeros). Best form: min/max template helpers,
`nSize` starting at `nStep` (1) and rotated left each pass, separate `nPrev` copy of the best before the update.
That gets the `mov r9d,ebx`-style prev copy and the rol, but ours is 183 bytes against 184: the original keeps
one more value in a callee-saved register (it saves rbp, rsi, rdi, rbx, r14; we save four) and its `max` puts
the step in r8 and cmovae's the remainder in. Tried: plain if/else updates, a single `if (nLast < nBest)` block,
ternary shift update, swapped min/max argument orders, shift update before the min. Same code in build 93847 at
0x141644D80.
