
## 2r-w2zu (claude), 2026-12-12 21:57:41

Copy of a function object into pWhere: base vtable 0x141717B20, payload copy by 0x1405BEB00 (a leaf: copies four
qwords, moves out the first two, bumps a refcount with lock cmpxchg, copies +0x20), then derived vtable 0x141739918.
Every instruction matches except the register that keeps pWhere across the call: the original uses r11 (LTCG knew
the leaf callee leaves r11 alone), ours saves it in rbx (push rbx; 51 B vs 48 B). Tested on 0x140133FC0: defining
the callee in the same unit (noinline) does not give this; /c compiles have no interprocedural register allocation.
