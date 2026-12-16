
## 2r-pty9 (claude), 2026-12-12 22:24:24

Compiler-generated SEH filter funclet (CRT): `push rbp; mov rbp, rdx` takes the parent frame, stores the EXCEPTION_POINTERS at [rbp+78h], the code at [rbp+3Ch] and 0xE06D7363 at [rbp+40h], and returns code == 0xE06D7363 (the C++ exception code), i.e. the filter of an `__except(GetExceptionCode() == 0xE06D7363)` inside a vcruntime/CRT function. It only exists as part of its parent function's __try; a standalone function can't produce the frame-relative stores. Suggest marking it as runtime/funclet.

## 2r-t04a (claude), 2026-12-16 14:04:49

# 0x00000001415AB910

Compiler-generated SEH `__except` filter funclet in CRT/vcruntime code (`push rbp; sub rsp, 0x30; mov rbp, rdx; mov [rbp+0x78], rcx; ... cmp ecx, 0xe06d7363; sete al; mov [rbp+0x38], eax; mov eax, [rbp+0x38]; add rsp, 0x30; pop rbp; ret; int3`).

Implements `__except(GetExceptionCode() == 0xE06D7363)` referencing its parent function's stack frame via `rbp = rdx`. Cannot be compiled as a standalone top-level C++ function (standalone returns 15 B vs 52 B); can only be produced as a child funclet of its parent `__try/__except` function or excluded as runtime/funclet.
