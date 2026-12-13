
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:12:48

# 0x14043D940 (2r-l7c7)
Record 21 (byte 0x2A): if state 0 clear, find quest 19; nInitNo 2 or 3 sets state 2; quest byte 0x25 nonzero sets
state 3. candidate.cpp is 152 vs 153 bytes: same logic and the same `sub edx,2 / cmp edx,1` switch, but retail
copies the flag-buffer holder into r9 and walks the quest list in rax (so the not-found exit returns rax with no
`xor eax,eax`); ours keeps the holder in rax and walks in rcx. Tried an inlined QUESTS_GetQuestData helper,
early return on !quest, `||` form, separate ifs. The quest byte at 0x25 has no tree name yet (called b25).
