
## 2r-8hy5 (claude), 2026-12-14 06:13:17

# 0x140F84110

Empties an array of 16-byte entries (resize to zero): for each entry from the end, frees its buffer through the
free hook g_141DE7278 (fallback sub_1407E3030) and clears the pointer, then stores the new count.
Also zeroes the ints at +0x48 and +0x60; the array is at +0x50.

The body shape is right (index = zero-extended count + sign-extended delta, loop counts the removed entries down).
What differs is the prologue: the original saves the loop counter's register in the home area up front and
skips the separate rdi save, keeps rcx as the zero-extended count, and spills nothing in the loop. Our build
picks rsi/rdi/rbp in a different order and spills rdi. Tried int and long long deltas, index vs end-pointer
forms. Register-choice family.
