
## 2r-5d28 (claude), 2026-12-22 03:51:41Z

# 0x140644D30 notes

blz::vector insert-gap for 0x30-byte, 16-aligned elements (movaps copies): sets the new size first, then either
shifts the tail in place (two cases: gap inside the live range, or past the old end) or grows to
max(new size, capacity * 1.5), copies both halves around the gap into the new buffer, frees the old one if owned and
clears the not-owned bit. Writes {gap begin, end of the moved-over part, gap end} to the result and returns it.

best.cpp (722 vs 681) has every block right: the loops, the order of the result stores, the bitfield capacity write
and clear, the allocator through a function-pointer local, and the old pointer loaded before the Free call.
Left: retail keeps the new size in rdi, the count in r15 and the 0x7FFF... mask in r13 for the whole function, with
one shared epilogue; ours keeps them in volatile registers, rematerialises the mask, and duplicates the epilogue in
the two in-place returns. Putting the grow branch first is 682 bytes but flips the block order (worse).
