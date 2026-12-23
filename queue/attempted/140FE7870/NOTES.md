Family 2 seed 140FE7870 (925 bytes): source shape established from disassembly.

Helpers:
- 140F08780 is a 66-byte out-pointer helper `Axis* f(Axis* pOut, int first, int second)` that zeroes the three
  floats in pOut and writes +/-1 to `abs(nAxis)-1`; local body reproduces the original 66 bytes and relocations.
- 140F088A0 (anonymous namespace, noinline) reproduces the original 160 bytes.

Caller structure:
- `Desc { void* pItems; unsigned nCount; unsigned nType; }`; early return `if (nType != 12 && nCount != 1)`.
- `pStore = pD ? pD->pStore : 0` before the vector helper; condition `if (nKey != g && (pD != 0 || pStore != 0))`.
- 12-byte Axis dir at [rbp-0x11], 16-byte Vec4 at [rbp+7], `Axis*` out-pointer call; vector scalar loads/stores and
  the three volatile write-backs to dir reproduce the target vector sequence exactly.
- Four Range locals r1..r4 are single function-scope locals reused across all three call sites at rbp-0x49..-0x79;
  nZero is address-taken at rsp+0x30 and passed in r4; Update is a 5-arg virtual call via vtable+0x20.

Remaining gap (why it is not EQUAL):
- Register allocation does not converge. With the out-pointer helper the function is 896 bytes with the same 0x118
  total stack footprint; the target pushes rbp,rbx,r13,r14 and lazy-saves rsi,rdi,r12,r15, keeping pD in r11,
  pStore in rdi, pA in r13, pB in r14, pC in rbx, nKey in esi, pCurrent in r12, nStart in r15, while our candidate
  uses rbx for pD, r11 for pStore, r14 for pA, rsi for pB, r15 for pC and lazy-saves r13/r12, shifting vec/axis
  offsets by 0x10 and adding 29 bytes of saves/restores.
- A struct-returning helper (`Axis f(int,int)`) hits 925 bytes exactly but MSVC materializes a return temp and copies
  it with 3 extra instructions (242 vs 239 instructions), so size is exact only with a non-target frame/copy.
- Tried both helper ABIs, shared vs scoped Range locals, C++14 and C++17 std, volatile and plain write-backs,
  declaration orders, and field/aggregate Range assignment. No shape produced target color assignment.

## 2r-l27b (claude), 2026-12-23 19:12:18Z

Family 2 seed 140FE7870 (925 bytes): source shape established from disassembly.

Helpers:
- 140F08780 is a 66-byte out-pointer helper `Axis* f(Axis* pOut, int first, int second)` that zeroes the three
  floats in pOut and writes +/-1 to `abs(nAxis)-1`; local body reproduces the original 66 bytes and relocations.
- 140F088A0 (anonymous namespace, noinline) reproduces the original 160 bytes.

Caller structure:
- `Desc { void* pItems; unsigned nCount; unsigned nType; }`; early return `if (nType != 12 && nCount != 1)`.
- `pStore = pD ? pD->pStore : 0` before the vector helper; condition `if (nKey != g && (pD != 0 || pStore != 0))`.
- 12-byte Axis dir at [rbp-0x11], 16-byte Vec4 at [rbp+7], `Axis*` out-pointer call; vector scalar loads/stores and
  the three volatile write-backs to dir reproduce the target vector sequence exactly.
- Four Range locals r1..r4 are single function-scope locals reused across all three call sites at rbp-0x49..-0x79;
  nZero is address-taken at rsp+0x30 and passed in r4; Update is a 5-arg virtual call via vtable+0x20.

Remaining gap (why it is not EQUAL):
- Register allocation does not converge. With the out-pointer helper the function is 896 bytes with the same 0x118
  total stack footprint; the target pushes rbp,rbx,r13,r14 and lazy-saves rsi,rdi,r12,r15, keeping pD in r11,
  pStore in rdi, pA in r13, pB in r14, pC in rbx, nKey in esi, pCurrent in r12, nStart in r15, while our candidate
  uses rbx for pD, r11 for pStore, r14 for pA, rsi for pB, r15 for pC and lazy-saves r13/r12, shifting vec/axis
  offsets by 0x10 and adding 29 bytes of saves/restores.
- A struct-returning helper (`Axis f(int,int)`) hits 925 bytes exactly but MSVC materializes a return temp and copies
  it with 3 extra instructions (242 vs 239 instructions), so size is exact only with a non-target frame/copy.
- Tried both helper ABIs, shared vs scoped Range locals, C++14 and C++17 std, volatile and plain write-backs,
  declaration orders, and field/aggregate Range assignment. No shape produced target color assignment.
