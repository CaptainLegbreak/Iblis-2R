
## 2r-pty9 (claude), 2026-12-21 22:40:35Z

# 0x140274A20 notes (chat 2r-pty9)

Item check: returns 0 when the item's type is 4, it has item flag 0x1000 or 0x800, its record lacks bit 0 at +0xE4,
its type record (version 1 only) has +0x10 set, its record has +0x13A set and code is not "leg ", its link (14027D6D0)
points at a type-4 target, or its quality is 4..9; otherwise 1. Three D2_ASSERTs (record, item, item type 4).

Best try is in candidate.cpp (463 vs 481 bytes after dropped-argument setups). Everything lines up except:
- retail does not thread the null checks: after the 0x1000 flag test it tests the item pointer again and lays the
  null case (class id -1, version 0) first; ours jumps straight into the non-null case;
- retail loads the version byte into ecx, compares cl with 1 and passes the same ecx to 14025BCE0; ours compares memory
  and passes a constant 1;
- retail reads the type record's +0x10 byte with movzx/test eax (an int-returning helper), ours with cmp byte.
Tried: bool vs int flag helpers, ?: vs if/else for the class id, a local version variable, inline helpers.

## 2r-8osc (claude), 2026-12-24 00:12:06Z

Int flag getter and unsigned -1 for the class id settle most. Left: order of the null arm for class id and version, the version compared through ecx, and quality tested for null and type again after the 0x800 flag.

## 2r-8osc (claude), 2026-12-24 01:30:26Z

# 0x140274A20 (2r-8osc, 2026-12-23)

one test: the original has movzx eax,[rax+10h]; test eax,eax over the null path, ours cmp byte [rax+10h],0.

Written as ONE return expression (see MATCHING_LESSONS, "one return a && b expression"): 5 differences left from 18. Tried ~40 forms of the +0x10 getter, an empty loop, memcmp (which costs a register).
