
## 2r-7a4c (claude), 2026-12-22 07:04:23Z

# 1404C5370 — UTF-8 character counter (calls decoder 140BC9980)

Status: logic and control flow match (switch on decoder result, case 3 `++q; if (!bFirst) q = pPrev;`), 237 vs 238 bytes.

Blocker: the original keeps `q` in r11 across the call to 140BC9980. r11 is volatile, so this only
works because LTCG knew the leaf callee never touches r11 (it uses rax/rcx/r8/r9/r10 only).
Our compile sees the callee as an external, so q goes to a callee-saved register and every
register choice after that shifts (pStart spills to the stack, cmovne instead of cmove).

Needs: tooling that lets the build see 140BC9980's register usage (same-TU LTCG with the
callee body, or a per-callee clobber list). Best draft is candidate.cpp.

## 2r-oahk (claude), 2026-12-22 09:53:17Z

# 1404C5370 notes (2r-oahk)
- All 74 instructions are right; only the callee-saved registers are dealt out differently (ours is 2 bytes longer for it). Retail: p rbx, size rbp, end rdi, first sil, budget r12, start of the character r13, byte before r14, count r15.
- The decoder 0x140BC9980 is in the unit with its exact body. The byte pointer kept over the call (`mov r14,r11`, then `inc r11; test sil,sil; cmove r11,r14`) needs `++p; p = !bFirst ? pByte : p;`: with `if`, or with the ternary the other way round, the copy is folded away. The same line made 0x1404C50D0 equal, there with the size read before the pointer.
- Tried without effect on the registers: declaration orders, int/bool/char flag, one or two inline helpers by value and by reference, a view struct, the ways to write the length.

## 2r-oahk (claude), 2026-12-22 10:09:23Z

# 1404C5370 notes (2r-oahk)
- All 74 instructions are right; only the callee-saved registers are dealt out differently (ours is 2 bytes longer for it). Retail: p rbx, size rbp, end rdi, first sil, budget r12, start of the character r13, byte before r14, count r15.
- The decoder 0x140BC9980 is in the unit with its exact body. The byte pointer kept over the call (`mov r14,r11`, then `inc r11; test sil,sil; cmove r11,r14`) needs `++p; p = !bFirst ? pByte : p;`: with `if`, or with the ternary the other way round, the copy is folded away. The same line made 0x1404C50D0 equal, there with the size read before the pointer.
- Tried without effect on the registers: declaration orders, int/bool/char flag, one or two inline helpers by value and by reference, a view struct, the ways to write the length.
- Second round: only two registers are swapped, the bytes left (retail rbp, ours r14) and the kept byte pointer (retail r14, ours rbp). A do/while inner loop (which put 0x1404C52A0 right), a by-reference helper with `n = p - q; goto Done;` exits, and the view-struct form that made 0x1406D6C20 equal all leave that swap or do worse.

## 2r-oahk (claude), 2026-12-22 10:50:15Z

# 1404C5370 notes (2r-oahk)
- All 74 instructions are right; only the callee-saved registers are dealt out differently (ours is 2 bytes longer for it). Retail: p rbx, size rbp, end rdi, first sil, budget r12, start of the character r13, byte before r14, count r15.
- The decoder 0x140BC9980 is in the unit with its exact body. The byte pointer kept over the call (`mov r14,r11`, then `inc r11; test sil,sil; cmove r11,r14`) needs `++p; p = !bFirst ? pByte : p;`: with `if`, or with the ternary the other way round, the copy is folded away. The same line made 0x1404C50D0 equal, there with the size read before the pointer.
- Tried without effect on the registers: declaration orders, int/bool/char flag, one or two inline helpers by value and by reference, a view struct, the ways to write the length.
- Second round: only two registers are swapped, the bytes left (retail rbp, ours r14) and the kept byte pointer (retail r14, ours rbp). A do/while inner loop (which put 0x1404C52A0 right), a by-reference helper with `n = p - q; goto Done;` exits, and the view-struct form that made 0x1406D6C20 equal all leave that swap or do worse.
