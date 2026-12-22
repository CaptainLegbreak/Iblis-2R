
## 2r-cl07 (claude), 2026-12-22 19:34:54Z

# 0x14108E510

Appends a counted reference to a list and records (ref, index) in a hash table at +0x10, returning the index or none. Logic, layout and callees are right (388 of 392 bytes). The original merges the three outcomes of the inlined table insert (negative index, grow failure, insert result) into eax and compares once, then sets the conditional-temporary flag; MSVC here threads the compare into each branch. Tried: int or Index return, by-value entry, ternary and if-block shapes.
