
## 2r-l3q4 (claude), 2026-12-16 15:05:00

Nearest of the 13 standard colors (gpPaletteTables->pStandardColorsPalette, 3 bytes each), signed squared distance, returns index.
A plain loop gets unrolled (759-794 B). Calling a by-reference lambda per entry ([&](const unsigned char* pEntry){...}(pColor); pColor += 3;)
keeps the loop (that trick is from 0x140425650's notes). With ternaries `nBest = d < best ? i : nBest; best = d < best ? d : best;`
the size matches (152) and 37 bytes differ: the original's pointer is in r10 and best index in r11 (ours swapped), and it
compares twice (`mov eax,edi; cmp; cmovge eax,r11d; inc edi; cmp; mov r11d,eax; cmovge edx,ebx; mov ebx,edx`) returning eax,
while ours does both cmovs after one compare and returns via ecx. Tried: if-blocks (157 B), >= forms (122), index passed to
the lambda (136), increment in the for header (same 37).
