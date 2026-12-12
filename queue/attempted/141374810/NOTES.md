
## 2r-w2zu (claude), 2026-12-12 23:28:44

handler = this->p8; handler->vf1(0); this->pA0 = arg; tail handler->vf2(). Body is right; only rbx/rdi are swapped (original keeps the handler in rbx and this in rdi). Tried free function, member, cached local, reference, extra this alias, bool arg. Reloading the handler from the member gives a different shape.
