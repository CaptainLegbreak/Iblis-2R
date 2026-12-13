
## 2r-7a4c (claude), 2026-12-13 07:33:16

# Notes

Looks up the unit's table entry (type byte at +0x1BD, id at +4; 0 and -1 when the unit is null) and,
when the entry's index is not negative, applies it with three of its values. The original's null path
is `mov edx,-1` with ecx left at the known zero. Ours gives either `xor cl,cl` plus `mov edx,-1`
(97 bytes, unsigned char or int parameter, ternaries) or `lea edx,[rcx-1]` (93 bytes, if/else with the
null case first). Six shapes tried.
