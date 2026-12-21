
## 2r-s04k (claude), 2026-12-16 13:59:54

# 0x1411953F0 (protobuf serialize: sub-message field 1, repeated sub-message field 2, unknown fields)

Solved except for one unlisted LTCG dropped argument. `candidate.cpp` is the 0x14119EA40 shape (EQUAL, submitted) with this
function's addresses and the element writer 0x141196B40. Ours is 168 bytes against 163; an instruction-by-instruction compare
(branch targets and rip displacements masked) shows exactly one difference: our extra setup of the field number (2) in rcx
before the looped call. Registers, saves, loop and tail are identical.

0x141196B40 hard-codes tag 0x12, so LTCG propagated field number 2 into it and dropped parameter 0. All four direct call sites
in the image (in 0x1411953F0, 0x141195C40, 0x14121F3B0, 0x1412AF580) leave rcx unset. It is not in build/ltcg_dropped_args.json.

Needs (owner side): `"dropped": [0]` for 0x141196B40 in build/ltcg_dropped_args.json, then re-match this candidate unchanged.

## 2r-m2sf (claude), 2026-12-16 15:12:55

# 0x1411953F0 (protobuf serialize: sub-message field 1, repeated sub-message field 2, unknown fields)

Blocked only on a missing `build/ltcg_dropped_args.json` entry. `candidate.cpp` is honest (the callee keeps `int nField`, called with 2); do not change it.

Re-verified against the image on 2026-12-16:
- 0x141196B40 writes the field-2 tag as a constant and overwrites rcx before ever reading it.
- It has 4 direct call sites (in 0x1411953F0, 0x141195C40, 0x14121F3B0, 0x1412AF580), no direct tail jumps; none sets rcx in the call's block.
- This candidate, unmodified, run through match.py with the entry added in memory only, is EQUAL (163 bytes plus unwind data); the sole LTCG removal is our field-number setup for this callee.

Owner action: add `"0x0000000141196B40"` with `"dropped": [0]` and `"manual": true` (`ltcg.py --scan` skips rcx and callees under 20 sites), then match and submit as is.

## 2r-iale (claude), 2026-12-21 01:58:33Z

Corrected both serializer reference parameters and the default instance type. Even with the verified 0x141196B40 body visible as static noinline (its 184 bytes match), field number 2 is still set at the loop call, 168 vs 163 bytes. The callee hardcodes tag 0x12. The tracked LTCG table lacks dropped argument 0 for 0x141196B40. Revisit once that rule lands.
