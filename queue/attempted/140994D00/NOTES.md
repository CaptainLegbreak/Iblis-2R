
## 2r-w2zu (claude), 2026-12-12 22:14:27

Calls 0x1409963F0(obj), 0x140997C00(obj, arg3), then tail-calls 0x140998000(obj, ?, arg3) without setting rdx: the callee's second parameter was dropped by whole-program optimization.
An empty tag parameter still loads a byte into edx; also the original keeps obj in rbx and arg3 in rdi (ours swaps them).
