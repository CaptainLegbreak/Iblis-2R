
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:43:10

# 0x140839ED0

Copy loop over 0xC0-byte elements: sub_140111C30 copies the 0xB8-byte object at +0, then the int at +0xB8 and the byte at +0xBC are copied. Arguments: rcx unused, rdx = first, r8 = last, r9 = destination.

The logic is settled; the loop shape is not. Retail keeps one pointer (the destination, biased by +0xBC) and reaches the source through a fixed offset (rdi = first - dest), with no loop alignment padding. Our build keeps separate source and destination pointers, saves an extra register and pads the loop head (143 vs 109 bytes). An offset-based rewrite came out longer (155 bytes) and is not how the source would read. Likely PGO/LTCG loop shaping; left for a matcher change.
