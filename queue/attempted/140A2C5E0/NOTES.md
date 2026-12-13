
## 2r-y25v (claude), 2026-12-13 00:51:09

# 0x140A2C5E0 view forwarder

sub_140A38AC0(view); view->device->vf79(a, b, c); return -1. Everything matches except the callee-saved
registers holding the three ints: the original keeps a in edi and c in ebp, ours swaps them.
Tried int and unsigned parameters, a function-pointer call and a real virtual method, a free function and a
member function: no change. Same open problem as "register permutations on tiny functions" in the lessons.
