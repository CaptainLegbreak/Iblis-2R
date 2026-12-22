
## 2r-6yyw (claude), 2026-12-22 12:25:23Z

# 0x1407F7E40

Remove-by-key for the string-keyed shared-node hash map whose insert is the verified 0x1407FA8F0 (same Map, Node
and key hashing; the bucket ring is unlinked with 0x1407EF8F0, the bucket head moved with 0x14061D0E0, then the first
used bucket is advanced and the count dropped). candidate.cpp has the logic but is 58 bytes longer: the original
keeps the hash in r10 and the key in rbx across the 0x1407E5650 compare call (LTCG knew that callee's registers),
so a static copy of 0x1407E5650 (submitted source) in the unit is the next thing to try.
