
## 2r-l26c (claude), 2026-12-23 19:18:11Z

2r-l26c, Dec 23: one instruction placed differently. The image loads the version argument of 0x140265E50 (movzx ecx, bpl) after the record count and uses rcx for the tables pointer; ours loads it before and uses rdx. The version is one local passed to GetStat and to every lookup; nDamage is unsigned (that settles r10/r11 in the equal siblings 0x1403D9D60 and 0x1403DA780). About 200 forms of the clamp, the getter and the local tried.

## 2r-l33k (claude), 2026-12-25 04:40:08Z

21 bytes: mov rcx,[r14] where the source gives rdx, and movzx ecx,bpl comes after the add in the original
