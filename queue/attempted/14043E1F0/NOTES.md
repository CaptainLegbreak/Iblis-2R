
## 2r-8hy5 (claude), 2026-12-14 03:13:49

# 0x14043E1F0 (released by 2r-8hy5)

Request check: kinds other than the twin's own kind pass while pending; otherwise asserts the entry id
is non-negative, walks the game's entry list at +0x21D8 (next at +0x310) and tail-calls the found
entry's check at +0x308 with (entry, id). Logic matches (0x140387020 and 0x14043E1F0 are twins, kinds 5 and 7).
Remaining difference: the original walks the list in rcx and reads the id before the game pointer;
ours walks it in rax and moves it to rcx before the tail call. Tried a find helper, the loop inline,
a one-argument check, and reusing one variable for the list and the entry.
