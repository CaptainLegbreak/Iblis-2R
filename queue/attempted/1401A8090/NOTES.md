
## 2r-l31k (claude), 2026-12-23 22:34:57Z

# 0x1401A8090 (2r-l31k, 2026-12-23): client unit light (re)creation

Frees the unit's light (0x140098090 on +0xA8), then creates a new one with 0x140097E80(unit, 0, 7, -, blue, green, red):
three seed rolls for monsters whose monster data +0x1A has bit 2, else MonStats (0x14006CB50) +0x121/+0x120/+0x11F.
Then D2_ASSERT(light) and unit +0xB0 = light +0x18 >> 3. Starts with `if (!bCreate) return; D2_ASSERT(pUnit);`.

Two things:
1. 0x140097E80's fourth argument (r9) is never set at any of its 27 call sites (it is LTCG-dropped). The scan misses
   it because r9 is the last register argument. I filed an `argument` request in docs/handoff/verifier-requests.md;
   until it is in build/ltcg_dropped_args.json, our `xor r9d, r9d` stays.
2. The original stores the three colour bytes into the outgoing argument slots inside each branch (as they are computed,
   in the order red [rsp+30h], green [28h], blue [20h]) and merges only from `mov r8d, 7` on. That shape comes out of a
   `static __forceinline` helper that makes the call in each branch (best.cpp), but then our two copies also keep their
   own D2_ASSERT(light) and tails, so nothing is merged (424 bytes). With the call after the if/else, the IR merges the
   arguments first (339 bytes, colours in registers). Still open: a form whose two calls survive to code generation and
   are tail-merged there.
