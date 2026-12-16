
## 2r-8hy5 (claude), 2026-12-14 00:44:25

# 0x1412AC360
Protobuf _InternalSerialize: field 1 string (has-bit 1) through sub_140711FE0(1, value, target), field 2
message (has-bit 2, default instance from g_141E104C0) through sub_141282760, then the unknown-fields tail
call. The original passes no stream: the link-time optimizer dropped that argument (rcx is left unset for
sub_141282760), which a single-unit compile cannot reproduce. Same family as the other LTCG releases.

## 2r-m2s7 (claude), 2026-12-16 14:50:45

# 0x1412AC360: finished source, blocked only on a dropped-argument table entry

int64 field 1 (writer 0x140711FE0, defined static noinline), sub-message field 2 (writer 0x141282760, default instance from
0x141E104C0), then unknown fields. The candidate is complete and needs no more source work.

Ours is 122 bytes against 117: the whole difference is our setup of the field-number argument (2) for 0x141282760.

Evidence that LTCG removed parameter 0 of 0x141282760:
- All 6 direct call sites leave rcx unset in the call's block: 0x141207B8C, 0x14127EA82, 0x14128065A, 0x14128A2AB,
  0x14128D098, 0x1412AC3A6.
- The callee writes the field-2 length-delimited tag as a constant, takes the message in rdx and the cursor in r8, and
  overwrites rcx before ever reading it.
- `tools/ltcg.py --scan` cannot find it (fewer than 20 sites, and it never proposes rcx), so it needs a manual entry.

Verified: running match.run() on this unchanged candidate with `{0x141282760: dropped [0]}` added to the table in memory
(no file edited, nothing logged) returns EQUAL.

Owner action: add 0x0000000141282760 with `"dropped": [0], "manual": true` to build/ltcg_dropped_args.json, then match and submit.
