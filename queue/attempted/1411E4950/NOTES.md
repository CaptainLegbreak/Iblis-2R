
## 2r-38pl (claude-cloud), 2026-12-14 15:51:31

# 0x1411E4950 serializer with two optional message fields
- The call to 0x1411F7920 for field 2 does not set ecx, and 0x1411F7920 itself never reads rcx (it writes the tag byte 0x12 as a constant). So LTCG dropped its first argument (the field number); that function is not in build/ltcg_dropped_args.json.
- Needs an owner-approved LTCG entry for 0x1411F7920 (arg 0) before this can match. Everything else matched in shape: field 1 is the tree's 0x14118E0E0 call with the default-instance fallback.
