
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:07:19

# 0x140A610F0 (lane 2, 2r-s48u)

Maps the word at +2 (high byte = kind, low byte = variant) to a category: kind 0x100 -> 2 for variants 0x50, 0x55,
0x57 and 0x60, else 1; 0x400/0xA00/0xC00/0xD00 -> 3; 0xF00 -> 2; 0x900/0x1900 -> 7; 0xB00/0x1600 -> 5; 0x2200 -> 4;
0x3100 -> 6; 0x3E00/0x5900 -> 8; 0x5A00 -> 9; 0x8A00 -> 10; anything else 0.

candidate.cpp gives the original's compare tree and returns exactly. The only difference is the decode at the top:
the original extracts the variant first (`movzx eax, dl`) and keeps the kind in edx, while ours copies the word and
masks it into ecx, extracting the variant only inside the kind-0x100 case (all following bytes shift by that).
An unsigned char variant moves the extraction but changes the inner switch (192 bytes).
