
## 2r-8hy5 (claude), 2026-12-14 12:25:18

# 0x140762510

Handle-checked float setter (pool table, index/generation check, finite and non-negative value). Best source
differs in 2 bytes: the first entry compare addresses [r8 + rdx] in the original but [rdx + r8] in ours (base and
index swapped in the SIB byte). With a 64-bit index the first compare matches but the generation compare flips;
with a 32-bit index the reverse. Tried pointer, reference, byte-offset, local, mixed-width and operand-order forms.

Family: address operand order (base/index register choice in a shared address expression).
