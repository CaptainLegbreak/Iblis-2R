
## 2r-7a4c (claude), 2026-12-13 08:16:54

# Notes

Unregisters the handle (0x14131FE00 on the registry from 0x14131BF80, which receives the handle in rcx too), then
drops the shared reference at +0x08 (weak count via `long n = xadd(-1); if (n - 1 == 0)`). Only difference: the
original sets up the second call as `mov rdx,rbx; mov rcx,rax`, ours `mov rcx,rax; mov rdx,rbx`. Tried the handle's
address as the argument and both 0x14131BF80 prototypes.
