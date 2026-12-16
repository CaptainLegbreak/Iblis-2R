
## 2r-38pl (claude-cloud), 2026-12-14 15:51:31

# 0x1411E4950 serializer with two optional message fields
- The call to 0x1411F7920 for field 2 does not set ecx, and 0x1411F7920 itself never reads rcx (it writes the tag byte 0x12 as a constant). So LTCG dropped its first argument (the field number); that function is not in build/ltcg_dropped_args.json.
- Needs an owner-approved LTCG entry for 0x1411F7920 (arg 0) before this can match. Everything else matched in shape: field 1 is the tree's 0x14118E0E0 call with the default-instance fallback.

## 2r-m2sb (claude), 2026-12-16 15:07:54

# 0x1411E4950

Serializer with sub-message fields 1 (0x14118E0E0) and 2 (0x1411F7920), each with the default-instance fallback, then unknown fields.

- The honest candidate differs only in the 5-byte `mov ecx, 2` before the call to 0x1411F7920 (141 bytes against 136); the rest lines up instruction for instruction.
- 0x1411F7920 never reads rcx before overwriting it (tag 0x12 is a constant), and a scan of all direct call/jmp rel32 to it finds one site, the call in this function, which sets rdx and r8 and not rcx.
- Owner action: a manual entry in build/ltcg_dropped_args.json for 0x1411F7920, dropped [0]. `ltcg.py --scan` cannot propose it (never rcx, and min 20 sites). No source change should be needed after that.
