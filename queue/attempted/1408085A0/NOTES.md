
## 2r-y25v (claude), 2026-12-13 00:19:22

# 0x1408085A0 random float draw

Shape is settled: if the index is below 624, take state[index] and index + 1; otherwise regenerate
(sub_1408088E0) and take state[0] and 1; store the new index, keep the low 23 bits, OR in 0x3F800000
and subtract 1.0f.

What is left: the original keeps `this` in rdx across the call to sub_1408088E0 (no push rbx, `mov rdx, rcx`
before the branch). That is whole-program register allocation: LTCG knew the regenerate function leaves rdx
alone. A single-unit compile saves `this` in rbx instead (88 bytes against 80). The float is also built
with movd in the original; ours went through the stack when written as a union.

Untried: a form that makes the compiler pick rdx without a call (unlikely), or a recorded LTCG exception.
