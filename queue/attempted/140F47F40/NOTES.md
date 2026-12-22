
## 2r-cl07 (claude), 2026-12-22 05:20:28Z

# 0x140F47F40 notes (2r-cl07, Dec 22)

Ported from the matched neighbour 0x140F48300: reset the axis {0,0,1} and the value {0.0, false}, release the held ref at +0x60 (vtable slot 1 on the last ref), then release every entry of an inline pointer list (count at +0x88, 8-byte aligned storage from +0x8C; slot 0 with 0 then the free hook on the last ref), zero the count, and tail-call 0x140F0A5F0.

Result: 254 bytes against 254, 9 bytes differ:
- The original keeps rbx/rsi/rdi in home slots +0x10/+0x18/+0x20. Ours uses +0x8/+0x10/+0x18, as if the original had reserved one more callee-saved register and then dropped it (the same thing shows as an unused saved rbp in 0x14104EEF0).
- The aligned base goes in rcx in the original, rax in ours.

The loop shape is solved: `end = data + count; for (long long i = -(int)count; i < 0; ++i) end[i]` gives the original's neg/movsxd/jns form. The candidate has it inside an EntryList::Clear(). Tried a pointer loop, an unsigned count and other alignment expressions.
