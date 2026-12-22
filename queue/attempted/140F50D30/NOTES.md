
## 2r-uct3 (claude), 2026-12-22 03:31:13Z

# 0x140F50D30 — copy three arrays from one locked object to another

Best source: candidate.cpp (303 of 311 bytes; logic agrees).

- rcx = source, rdx = destination; locks destination (+0x20) then source, unlocks in reverse (tail jump).
- +0x48: calls 0x140F50E70 (buffer assign). +0x58: inline assign with an element-by-element copy (placement new,
  null check per element). +0x68: inline assign with memcpy (same body as 0x140F50E70).
- Remaining differences:
  - Original keeps an up-counter (`xor edx,edx` ... `inc edx; cmp edx, esi; jb`) for the +0x58 copy loop and re-tests
    the count; ours becomes a down-counter (`sub rdx,1; jne`). Tried index/pointer forms, member size as the bound,
    an int counter and a separate inline copy helper.
  - Shrink-wrapped r13/r15 saves and the push set (rsi/rdi/r14 vs r12/r15) differ from ours.
- Family: shrink-wrapped saves plus loop form. Hand back.
