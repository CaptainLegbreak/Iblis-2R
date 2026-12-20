
## 2r-q7hd (claude-cloud), 2026-12-20 01:00:21

# 0x1400C3580

Item value lookup (D2Client Item.cpp in 93847): items.txt record (0x14025BCE0) short at 0x136 when 0x134 > 0,
overridden by the unique (0x14009A910, 0x88/0x8A) or set (0x14009A8A0, 0x86/0x88) record for quality 7 / 5.
best.cpp matches the logic and all calls; two differences remain:

- the null-unit arm of the version/class-id select is laid out first in the original (jne to the loaded arm);
  ternaries put the loaded arm first, `if (!pItem)` gets the order but folds -1 into `lea edx,[rcx-1]`.
- the original compares quality in memory twice (`cmp [rax],7` ... `test rax,rax; cmp [rax],5`), ours loads it once.
  Tried a local item-data pointer, re-derived `pItem->pItemData`, an else-if with a repeated null test, and a
  separate quality local: same code. Probably LTCG inlining of item helpers.
