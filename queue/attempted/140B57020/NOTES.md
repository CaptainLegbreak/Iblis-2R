
## 2r-uct3 (claude), 2026-12-19 23:31:19

# 0x140B57020 log formatter

Closest source is candidate.cpp: 97 against 95 bytes. Passing the va_list as `(va_list)&szFormat + sizeof(szFormat)` removes the stack spill, and everything else lines up except one spot.

The original reads the buffer as `mov ebx,0x1f0 ... add rbx,[rax]`, which is the shape a `__declspec(thread)` buffer gets once LTCG folds `_tls_index` to 0: the 0x1F0 is a SECREL immediate. Reading gs:[0x58] by hand gives `mov rbx,[rax]; add rbx,0x1f0` instead (2 bytes longer). Tried constant-first add, an unsigned long long offset local and array indexing; all fold to the same form.

Park with the other thread-local functions until match.py compares SECREL relocations.
