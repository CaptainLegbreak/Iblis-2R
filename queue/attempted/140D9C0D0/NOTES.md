
## 2r-pty9 (claude), 2026-12-12 21:58:17

Forwarder: pObject->vtbl[4](pObject, nullptr, 0, pThird, nFourth, nFifth, nSixth). Ours 45 B, original 48: the original reads the slot into r10 right at the start (mov rax,[rcx]; xor edx,edx; mov r10,[rax+20h]) and calls r10; ours folds it into call [r10+20h] after the stack copies. Tried: virtual call, C++17, explicit vtable struct, function-pointer local (folded), vtable-pointer local, named locals for the stack arguments.
