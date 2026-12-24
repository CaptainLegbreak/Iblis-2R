
## 2r-8osc (claude), 2026-12-22 21:14:50Z

Partial: the flow, the constants and the missile's fields are right. The flag setter needs the set-or-clear form (load, or, store).
Tried: sub-missile creation as a helper or in place, the data getter as a helper or in each accessor, nested ifs for the two early returns.

## 2r-l39k (claude), 2026-12-24 03:52:39Z

# 0x140402430 MISSMODE_SrvDo23_24 (2r-l39k, 2026-12-24)

Rewritten; all the logic and nearly every instruction are in place. What settled it:
- The create helper takes its numbers by `const int&`, in the order (loops, cast id, skill level, skill, missile id): evaluated from the
  right, that gives the original's order (id copy, skill, level, loops, cast id) and all the registers.
- The flags are set as `MISSILE_SetFlags(p, MISSILE_GetFlags(p) | 4)` (`mov ecx,[..]; or ecx,4; mov`), not with `|=`.
Left (three places):
- the missile data pointer is loaded again after the flag test; the original keeps it in rax. The id's `const int&` temporary seems to
  cause the reload: by value the reload goes away, but so does the `mov r9d,ecx` copy.
- our flags value sits in r8d, the original has ecx.
- `mov eax,2; jmp` comes after the `ret` in the original, before the cookie check in ours.
A 500-second random walk from this source found nothing better.
