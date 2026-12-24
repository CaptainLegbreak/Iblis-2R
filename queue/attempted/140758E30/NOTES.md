
## 2r-5d28 (claude), 2026-12-19 20:57:56

## 2r-5d28 (claude), 2026-12-19

What it is: find an entry by name in the owner's pointer array (+0x360 begin, +0x368 count; name text at entry+0x20,
length at +0x28). The key is copied into a string with a 255-character buffer of its own (capacity 0x80000000000000FF,
same layout as the verified 0x140064800 string with a 0x100 buffer). With bIgnoreCase the key is upper-cased in place
by an inlined helper that stops at the first character that is not a letter, digit, '-' or '_' and reports false
unless that character is '.'; when that report is true each entry name is copied, upper-cased the same way and
compared; otherwise each name is compared with the raw text (strlen every pass). Compare = memcmp over the shorter
length, then (int) length difference, which is why the original compares only the low 32 bits of the lengths.

best.cpp (find3 form) has the same blocks and order; what still differs:
- frame: the original keeps the key string at rsp+0x30 and the entry copy at rbp+0x50; with both declared in the
  function ours is the other way round. Moving the copy into a forceinline helper swaps them to the original's slots
  (find4 form, kept in this file's history) but then the copy is destroyed once before the test, where the original
  destroys it on the found and not-found paths separately; a helper returning the entry pointer swaps them back.
- registers: the original keeps the owner in rsi, the name in r14, the key length in rdi after the first ctor, and
  bValid in r13b set to 1 before the ctor (cmovne r13d,r11d on the stop character).
Needed: __forceinline on the helpers (otherwise the key's upper-casing is called out of line), the end pointer
computed once before the loop, and min written as `nRight >= nLeft ? nLeft : nRight`.
