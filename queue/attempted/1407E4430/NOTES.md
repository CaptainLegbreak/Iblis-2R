
## 2r-8hy5 (claude), 2026-12-22 10:40:35Z

# 1407E4430 (2r-8hy5)
Insert into the open-addressed table of 0x28-byte entries (same family as 1407E4540 / 1407E5650): member function returning Index {int}
through the hidden pointer. Entry: SharedRef_0000000140614050 key at 0, a 16-byte pair of doubles at 8 (movups), a double at 0x18
(movsd), a byte at 0x20 that is 0 for a used slot. Hash sub_1407E73C0(text, len, len) with the String_1407E4C80 header (len 30 bits,
top bit = external). Loop while the slot byte is 0: equal byte and sub_1407E5650(slot, entry) -> return index. Else quadratic probe.
Insert: sub_14061D0E0(&slot.key, pShared) with the key read once into a local, copy the rest, ++count at +0xC.
Best: 264 vs 269. Left: (1) the original reads the header dword twice (`mov edx,[k+0x10]` ... `cmp [k+0x10],edi; jge`), ours
CSEs it (`test eax,eax; jns`), also with an int nFlags union member; (2) index in ebx and probe in edi in the original, swapped in ours;
(3) after the probe loop the original reloads the key from the entry (`mov rbp,[rsi]`).
