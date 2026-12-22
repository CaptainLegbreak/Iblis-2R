
## 2r-l12x (claude-lane12), 2026-12-22 08:10:43Z

Family of ten: basic_registry::assure<Component> with the component's type index inlined (0x14053C510, 0x14058BCB0, 0x14058CF20, 0x140590370,
0x1405918A0, 0x1405A5040, 0x1405A5CD0, 0x1405A6540, 0x1405A6FC0, 0x1408BB360). candidate.cpp is the verified assure (0x140536100) with
`static const int s_nId = g_counter++;` in place of the index call, C++17 (it decides the Allocate call's load order) and a plain virtual
Allocate. Two things are left:
1. tools/pgo.py moves only the first guard's initialiser. The second guard is `cmp [$TSS], eax ; mov [rsp+20h], rcx ; jg`: the scheduler put a
   store between the cmp and the jg, and the pass looks for the jg right after the cmp. Letting it skip plain `mov`s there gives the
   original's layout (tried in a local copy).
2. With that, 13 bytes differ, all one swap: the original keeps `this` in rsi and the pool data in rdi, ours the other way round. Tried without
   effect: __restrict, a pool pointer, a reference to the vector, a separate pThis, size_t index, Reset inlined by hand, a returned pointer.
