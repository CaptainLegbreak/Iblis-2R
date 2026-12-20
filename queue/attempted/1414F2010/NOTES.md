
## 2r-pty9 (claude), 2026-12-20 00:39:09

# 0x1414F2010 name split at last dot

Best source (candidate.cpp) compiles to the same size (420 bytes); 104 bytes differ.

Remaining differences:
- Stack slots: the GetName return buffer sits at rbp-0x39 in ours and rbp-0x11 in the original; the stem/empty string takes the other slot.
- Registers: out pointer and the 0x8000000000000000 capacity constant use rsi/rdi in ours and rdi/rsi in the original.
- The reverse-search loop is rotated in ours; the original tests the character first, then the zero index, then decrements and jumps back.

Tried without effect: do/while and pointer forms of the loop, swapped branch order, building the pair from temporaries through a two-argument constructor with move/copy constructors.
