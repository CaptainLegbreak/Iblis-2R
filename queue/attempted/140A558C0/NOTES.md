
## 2r-uct3 (claude), 2026-12-12 21:48:14

Hash combine of two 8-byte members: H(p->second) * 37 + H(p->first) (H = sub_1413A64B0). Every shape compiles to the right instructions, but the register choice is swapped: the original keeps p->first in rbx (loaded before the first call) and the product in edi; ours keeps p (or p->first) in rdi and the product in ebx.
Tried: pointer, reference and by-value pair; first member read into a local first (then rdi holds it); both members into locals; inline Combine(a, b) helper; member GetHash(); 37 on either side; unsigned types; 8-byte struct handles; long long members; C++17; hash accumulated in a local (48 bytes). None moved the registers. Next ideas: a template/functor (std::hash-like operator() on a const this), or a callee that is itself inline in the original's unit.
