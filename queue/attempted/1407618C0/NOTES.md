
## 2r-f14m (claude), 2026-12-16 14:30:03

# 0x00000001407618C0

Intrusive linked-list walk over `0xA0`-byte nodes (`ObjA +0x158` head index, `Node +0x3C` next index, `-1` sentinel), updating a 4-bucket sub-object at `ObjB +0x520` (`aBuckets[4]` of size `0x28` at `+0x30`).

## Exact 148-byte match except 2-instruction scheduling in `+0x3C..+0x54`

- Modelling the handle at `Node +0x8C` as a union/struct with bitfields (`unsigned int nBucket : 2; int nIndex : 30;` and `int nRaw`) reproduces the exact 148-byte size, exact register allocation, and exact bucket-offset arithmetic (`(5 * nBucket + 6) * 8`).
- Keeping `Sub* pSub = &pB->tSub` hoisted before the loop reproduces the exact prologue/loop registers (`rsi` = `pB`, `rdi` = `pSub`, `rbx` = `pNode`).
- Remaining 24-byte diff (`+0x3C..+0x54`) is pure scheduling of the same instructions:
  - With a single local `h` before the `!= -1` check and `&h` passed to `0x140762C60`, the copy of `eax` to `ecx` lands before the `-1` compare (matching `+0x3C`), but the stack spill of `h` to `rcx`'s home slot also lands before the `-1` compare (`+0x3E` instead of `+0x4D`).
  - With a second local `h2 = h` inside `if (h.nRaw != -1)` (or an inline `Update(h, pNode)` helper), the stack spill lands inside the `if` (near `+0x4B`), but the copy of `eax` to `ecx` also sinks inside the `if` (at `+0x46` instead of `+0x3C`), and `r8 = rbx` swaps with the `sar edx, 2`.

## What we tried
- Plain `int` with `& 3` / `>> 2` (143 B, shorter bucket offset arithmetic).
- Bitfield union (`unsigned int nBucket : 2; int nIndex : 30;`) both bare and wrapped in a struct, with `int` and `unsigned int` `nRaw`.
- Inline `Sub::Update(Handle, Node*)` with the `-1` check outside vs inside `Update`.
- Copying `h2 = h` inside the outer `if` vs inside the inner `if` (inner `if` forces an extra callee-saved register, 161 B).
- Passing `Handle` temporary to `const Handle&` (161 B).
- `for` loop with `continue`, ordered locals (`f`, `nBucket`, `nIndex`, `pBucket`), and `// iblis: std:c++17`.
