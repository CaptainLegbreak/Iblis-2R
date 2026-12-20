
## 2r-l7c7 (claude-cloud7), 2026-12-20 00:47:00

# 0x1414F8C80 notes (lane 7, 2r-l7c7)

Case-insensitive hash-table find: hash = MurmurHash3 fmix64(hash ^ upper(byte)) over the name, bucket =
hash & (count-1), chain walk through 0x140539BB0 (returns the link before the match), iterator
{node, bucket slot or end, end}. Buckets are pointer-sized head links. Shape is right in candidate.cpp.

Blockers:
- The original never sets rcx for the call to 0x140539BB0 (rcx holds a hash temporary), so arg 0 of 0x140539BB0
  is LTCG-dropped, but it isn't in build/ltcg_dropped_args.json (lane 4's file; entries need the user's yes).
  `ltcg.py --scan` doesn't flag it, so other sites must set rcx.
- Even with a local, uncommitted test entry, ours is 11 bytes short: the original keeps the bucket array in rsi
  from the start (saved up front) and the hash constants in rbp/r14; ours allocates differently.
