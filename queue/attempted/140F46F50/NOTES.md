
## 2r-7a4c (claude), 2026-12-21 05:29:10Z

# 140F46F50 — pool destructor: spin until 16 slots are free, then destroy the 16 slots and the lock

candidate.cpp: 270 bytes against 276. Compare with SYM="??1Pool_140F46F50@@QEAA@XZ>".

What already matches: lock wrapper (Enter/Leave/DeleteCriticalSection in a member's destructor), the
16 x 0xB8 slot array with virtual ~Slot at 0x140F48210 destroyed by the compiler, the counter passed by
reference (`unsigned int nTry = nCounter++;` gives the original `mov eax,esi; inc esi`), and the backoff
tiers (pause < 8, timed rdtsc pause < 16, SwitchToThread < 48, Sleep(0)).

Two things pull against each other in the timed loop:
- The clamp `if (e < 1) e = 1;` keeps the loop un-rotated like the original (rdtsc at the top, pause; jmp),
  but the compiler keeps the constant 1 in r14 (lea r14d,[rdi+1]; cmovl) and hoists &lock into rsi.
- A ternary or std::max clamp gives the original's `mov ecx,1; cmp; cmovge rcx,rax` and stops the lock
  hoisting, but the loop gets rotated (30 bytes longer).
Tried: helper Elapsed(), for(;;)+break, return instead of break, std::max both argument orders, unsigned
int wait.
