
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:09:13

Sets target->fValue = v*2-1 (constant at 0x141822600 is 1.0f), ORs 2 into +0xA4 and +0xA8, tail-calls 0x140D593E0(this, handle, 0).

- The emptiness test `state ? state->nCount == 0 : true` written as an inline member reproduces the sete/jmp/mov 1
  bool shape (best.cpp).
- Still different: the original moves rcx (this) to r9 up front, keeps the chain in rax and the bool in cl, reloads
  `[rdx]` (the handle's resource) after the test, and keeps source order (float store before the two ORs). Ours keeps
  the resource in r8, the bool in al, no reload, and moves the ORs ahead of the float math. Looks like the test was a
  cross-file inline under LTCG (less optimised; the reload suggests the compiler treated it as a call boundary).
- Tried: plain `||` form, local pState, C++17, folding the target null check into the condition.
