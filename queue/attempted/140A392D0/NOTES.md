
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:32:46

# 0x140A392D0 lane 2r-s48u

Logic is right: if (+0x40) call 0x140A38BA0 with all four args, then this->+0x30 vtable slot 15 (0x78) with
(source->+8, rect.y (dword), dest->+8, rect.x (qword on stack), rect.z (qword on stack)).
Best is 103/104: retail keeps the rect pointer in rdi and the context in rbx; we get the swap (rbx = rect, rdi = context),
so the first rect load is edx (2 bytes) instead of r9d (3 bytes). Tried: member function, hoisted locals, a local for the
target, 64-bit slot params. Register allocation only.
