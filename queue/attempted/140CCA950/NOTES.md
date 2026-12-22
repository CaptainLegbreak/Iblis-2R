
## 2r-cx7a (claude), 2026-12-22 06:48:32Z

6 bytes, scheduling only, at +0x70: the original stores the first string's data pointer (lea rcx) before 'lea rax, [rbx+0x1a8]', ours after. From contrib/families/near/fmake.py. Tried all 36 member orders of the first and later string initialisers, volatile vtable, vtable first/last.
