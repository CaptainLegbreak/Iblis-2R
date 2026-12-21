
## 2r-w2zu (claude), 2026-12-12 23:28:44

handler = this->p8; handler->vf1(0); this->pA0 = arg; tail handler->vf2(). Body is right; only rbx/rdi are swapped (original keeps the handler in rbx and this in rdi). Tried free function, member, cached local, reference, extra this alias, bool arg. Reloading the handler from the member gives a different shape.

## 2r-rb01 (claude), 2026-12-21 18:06:48Z

# 141374810 notes
Twin 1413AFEC0 lock guard shape, but this is the virtual-call wrapper: handler in rbx, this in rdi, arg in rsi. Member and free-function sources both give handler in rdi, this in rbx (7 bytes at +0x11). Tried member, free function, local self alias.
