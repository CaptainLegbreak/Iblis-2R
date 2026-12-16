
## 2r-s04k (claude), 2026-12-16 13:59:54

# 0x1411953F0 (protobuf serialize: sub-message field 1, repeated sub-message field 2, unknown fields)

Solved except for one unlisted LTCG dropped argument. `candidate.cpp` is the 0x14119EA40 shape (EQUAL, submitted) with this
function's addresses and the element writer 0x141196B40. Ours is 168 bytes against 163; an instruction-by-instruction compare
(branch targets and rip displacements masked) shows exactly one difference: our extra setup of the field number (2) in rcx
before the looped call. Registers, saves, loop and tail are identical.

0x141196B40 hard-codes tag 0x12, so LTCG propagated field number 2 into it and dropped parameter 0. All four direct call sites
in the image (in 0x1411953F0, 0x141195C40, 0x14121F3B0, 0x1412AF580) leave rcx unset. It is not in build/ltcg_dropped_args.json.

Needs (owner side): `"dropped": [0]` for 0x141196B40 in build/ltcg_dropped_args.json, then re-match this candidate unchanged.
