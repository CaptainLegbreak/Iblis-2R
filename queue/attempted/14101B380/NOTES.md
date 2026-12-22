
## 2r-cl07 (claude), 2026-12-22 10:08:08Z

# 0x14101B380 (listed as 192 bytes)

The listed bytes are only the head of a larger function: its branches go to 0x14101B6EA..0x14101B6F7 and the loop's hit path continues at 0x14101B440, about 0x380 bytes in all. The body calls 0x1407E3030, 0x1407ECC80, 0x1407F08C0, 0x14102A490, memset and the still-open 0x14101AD10.

Head: checks the object and its two pointers, the type id against g_0000000141EBB498, then scans a 24-byte record table (count at +0x18, base at +0x10) for an active entry whose +4 equals g_0000000141EBB4D8 and +0xc equals the key.

Not attempted further: the real size is outside this claim's range, and one callee is still open.
