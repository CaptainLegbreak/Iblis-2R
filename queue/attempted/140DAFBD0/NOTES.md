
## 2r-gg31 (claude), 2026-12-13 00:02:45

Close of the handle at +0x210: null returns 0; INVALID_HANDLE_VALUE clears it and returns 0x13;
otherwise CloseHandle, clear, return 0. Logic in candidate.cpp is right (72 vs 76 bytes): our
build tail-merges the "clear then return 0" path with the null path and stores an immediate 0,
while the original keeps two epilogues and clears with `xor eax, eax; mov [rbx+210h], rax`.
Tried nested if, a shared result variable, an integer handle field and a zero local.
