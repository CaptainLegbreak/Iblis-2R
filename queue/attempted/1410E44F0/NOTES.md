
## 2r-8hy5 (claude), 2026-12-20 23:47:23

# 1410E44F0 Table::Load (2r-8hy5)
Ours 202 vs orig 203. Original keeps this in rbx and size in edi/esi; ours puts this in rdi, size in ebx.
Tried goto-fail layout and nested-if layout; both give the same register choice. Likely register allocation / PGO block layout.
Fail block (pData=0, xor al,al) sits right after the size test in the original.
