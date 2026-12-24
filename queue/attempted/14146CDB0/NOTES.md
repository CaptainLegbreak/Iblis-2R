
## 2r-8hpw (claude), 2026-12-21 22:38:08Z

# 0x14146CDB0: cached hash of a name, a string-to-string map and an int

Computes once and caches (optional<u64> at +0x70, flag at +0x78): hash_combine (constant 0x517CC1B727220A95,
seed ^= h + C + (seed<<6) + (seed>>2)) over the name (+0x00), every key (+0x20) and value (+0x48) of an
ordered map whose head node is at +0x28 (node links: parent +0, left +8, right +0x10, null-terminated, SGI-style
increment with the final `if (x->right != y) x = y`), then fmix64 of the int at +0x38.

The cache is not std::optional: MSVC's optional assigns a scalar through a temporary (movups copy). A hand-written
optional whose operator= stores the value and then sets the flag only when unset gives the original's tail.

best.cpp is 397 vs 397 bytes but differs in each combine: the original copies the hash to rdx first
(`mov rdx, rax`) and adds it into seed<<6; ours adds seed<<6 into the hash. The final int combine also computes
seed>>2 before fmix64 in the original. Tried every operand order and grouping of the combine expression,
a by-reference combine, a by-value one returning the seed, a templated one calling Hash() inside, and the
combine split into statements: MSVC emits the same code for all of them.
