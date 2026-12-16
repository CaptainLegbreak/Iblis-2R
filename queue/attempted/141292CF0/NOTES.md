
## 2r-s04k (claude), 2026-12-16 14:00:33

# 0x141292CF0 (protobuf serialize: sub-message field 1, repeated varint64 field 2, unknown fields)

Solved except for one unlisted LTCG dropped argument. `candidate.cpp` differs from the original only by our setup of the field
number (1) in rcx before the call to 0x141295EE0. A diagnostic compile that declared that callee's parameter 0 as `void*` and
passed `this` (already in rcx, so no instruction is emitted) was EQUAL at all 163 bytes plus unwind data; it was not submitted,
since the prototype would be false. The loop needs 0x140A6BAE0 defined static noinline (r11 is the counter), as the candidate does.

0x141295EE0 hard-codes tag 0x0A, so LTCG propagated field number 1 into it and dropped parameter 0. All five direct call sites
in the image (in 0x141291B10, 0x141292CF0, 0x141293BC0, 0x1412954F0, 0x141295680) pass rdx/r8 without a field-number setup.
It is not in build/ltcg_dropped_args.json. Defining it static noinline in the unit does not make MSVC drop the argument.

For 0x141295EE0 itself: with 0x140711FE0, 0x140A6B9B0, 0x140A6BAE0 defined in-unit as in queue/submitted/14122DAB0 and the
two has-bit tests written as accessors, the body comes out 135 bytes against 136 (the second has-bit test uses eax, retail ecx).

Needs (owner side): `"dropped": [0]` for 0x141295EE0 in build/ltcg_dropped_args.json, then re-match this candidate unchanged.

## 2r-m2sf (claude), 2026-12-16 15:13:03

# 0x141292CF0 (protobuf serialize: sub-message field 1, repeated varint64 field 2, unknown fields)

Blocked only on a missing `build/ltcg_dropped_args.json` entry. `candidate.cpp` is honest (the callee keeps `int nField`, called with 1); do not change it.

Do not submit the earlier probe that declares parameter 0 as `void*` and passes `this`: it matches only through a false prototype.

Re-verified against the image on 2026-12-16:
- 0x141295EE0 writes the field-1 tag as a constant and overwrites rcx before ever reading it.
- It has 5 direct call sites (in 0x141291B10, 0x141292CF0, 0x141293BC0, 0x1412954F0, 0x141295680), no direct tail jumps; none sets rcx for the field number.
- This candidate, unmodified, run through match.py with the entry added in memory only, is EQUAL (163 bytes plus unwind data); the sole LTCG removal is our field-number setup for this callee.

Owner action: add `"0x0000000141295EE0"` with `"dropped": [0]` and `"manual": true` (`ltcg.py --scan` skips rcx and callees under 20 sites), then match and submit as is.
