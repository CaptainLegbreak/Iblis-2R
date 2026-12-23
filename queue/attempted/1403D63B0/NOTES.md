
## 2r-l26c (claude), 2026-12-23 19:18:11Z

2r-l26c, Dec 23: one instruction placed differently. The image loads the version argument of 0x1402ADBC0 (movzx ecx, bpl) after the record count and uses rcx for the tables pointer; ours loads it before and uses rdx. The version is one local passed to GetStat and to every lookup; nDamage is unsigned (that settles r10/r11 in the equal siblings 0x1403D6600 and 0x1403D6F00). About 200 forms of the clamp, the getter and the local tried.
