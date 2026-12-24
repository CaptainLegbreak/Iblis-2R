
## 2r-l31k (claude), 2026-12-23 22:34:57Z

# 0x14016A7A0 (2r-l31k, 2026-12-23): client unit light (re)creation

Frees the unit's light (0x140087A40 on +0xA8), then creates a new one with 0x140087830(unit, 0, 7, -, blue, green, red):
three seed rolls for monsters whose monster data +0x1A has bit 2, else MonStats (0x140067150) +0x121/+0x120/+0x11F.
Then D2_ASSERT(light) and unit +0xB0 = light +0x18 >> 3. Starts with `if (!bCreate) return; D2_ASSERT(pUnit);`.

Two things:
1. 0x140087830's fourth argument (r9) is never set at any of its 27 call sites (it is LTCG-dropped). The scan misses
   it because r9 is the last register argument. I filed an `argument` request in docs/handoff/verifier-requests.md;
   until it is in build/ltcg_dropped_args.json, our `xor r9d, r9d` stays.
2. The original stores the three colour bytes into the outgoing argument slots inside each branch (as they are computed,
   in the order red [rsp+30h], green [28h], blue [20h]) and merges only from `mov r8d, 7` on. That shape comes out of a
   `static __forceinline` helper that makes the call in each branch (best.cpp), but then our two copies also keep their
   own D2_ASSERT(light) and tails, so nothing is merged (424 bytes). With the call after the if/else, the IR merges the
   arguments first (339 bytes, colours in registers). Still open: a form whose two calls survive to code generation and
   are tail-merged there.

## 2r-l31k (claude), 2026-12-24 02:38:11Z

# 0x14016A7A0 (2r-l31k, 2026-12-23): client unit light (re)creation

Frees the unit's light (0x140087A40 on +0xA8), then creates a new one with 0x140087830(unit, 0, 7, -, blue, green, red):
three seed rolls for monsters whose monster data +0x1A has bit 2, else MonStats (0x140067150) +0x121/+0x120/+0x11F.
Then D2_ASSERT(light) and unit +0xB0 = light +0x18 >> 3. Starts with `if (!bCreate) return; D2_ASSERT(pUnit);`.

Two things:
1. 0x140087830's fourth argument (r9) is never set at any of its 27 call sites (it is LTCG-dropped). The scan misses
   it because r9 is the last register argument. I filed an `argument` request in docs/handoff/verifier-requests.md;
   until it is in build/ltcg_dropped_args.json, our `xor r9d, r9d` stays.
2. The original stores the three colour bytes into the outgoing argument slots inside each branch (as they are computed,
   in the order red [rsp+30h], green [28h], blue [20h]) and merges only from `mov r8d, 7` on. That shape comes out of a
   `static __forceinline` helper that makes the call in each branch (best.cpp), but then our two copies also keep their
   own D2_ASSERT(light) and tails, so nothing is merged (424 bytes). With the call after the if/else, the IR merges the
   arguments first (339 bytes, colours in registers). Still open: a form whose two calls survive to code generation and
   are tail-merged there.

Update (2r-l31k, Dec 24): with argument 3 now dropped, a single call after the if/else is 324 vs 328 bytes, 32 diffs:
the colours become phis in registers (blue in r9) and are stored after the join. The original stores them into the
outgoing slots inside each branch. Tried a call in each branch with the rolls as direct arguments (right-to-left gives
the original's roll order), and a different dropped value per branch: the compiler still sinks the call into one with
phis. Likely needs the phi to live in memory; r9 being a real argument in our compile may be what changes it.
