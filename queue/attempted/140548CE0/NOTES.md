
## 2r-c6q3 (claude-cloud-c6), 2026-12-14 22:28:53

# 0x140548CE0 (and its 73 same-shape siblings, 219 B): EnTT meta_any::try_cast<T>() shape

Shape (EnTT ~3.9): `if (node) { if (const auto info = type_id<T>(); node->info == info) return any_cast<T>(&storage);
else if (base = find_by<&meta_type_node::base>(info, node)) return base->cast(storage.data()); } return nullptr;`
- +0x00 the any's operation function (op 8 fills a type info, op 5 returns data()), +0x20 the type node (its info at +0).
- sub_1405452E0 returns `const TypeInfo*` (type_id<T>, 24 bytes: index, id, name view); sub_140548300 is the
  per-type id compared after op 8; sub_140548C50 is the base lookup, its result's cast function at +0x18 is
  tail-called on op 5's result.

Best: best.cpp, 16 bytes differ, all in the block right after the type_id call (+0x1D..+0x39): the original loads
the node into rdx first (`mov rdx,[rdi+0x20]`), moves the type pointer to rcx and compares against eax; ours keeps
the qword in rdx/rcx and the node in rax. Everything else (shared stack slot for the copy and op 8's info, lazy copy
in the else branch, tail call) matches.

Closer in spirit (v16 form, 216 B): passing the node as a second argument to sub_140548C50 and the type info BY VALUE
gives the original's `mov rdx,[rdi+0x20]` first (the node is find_by's 2nd argument; LTCG then dropped it because the
callee never reads it). Only the `mov rcx,rax` is then missing: ours keeps the type pointer in rax and compares ecx.
By const& instead of by value makes an eager full copy (204 B).
Tried without change: const copy, reference + copy, operator== (member, both operand orders), compare operand order,
C++17 and if-init/else-if, nested blocks, aggregate TypeInfo with `= {}`, StringView with a constructor, an inline
TryCast helper taking the info by value (224 B).
Next ideas: find what makes the register allocator put the type pointer in rcx (maybe find_by takes a third
argument, or the info is wrapped in a lambda/struct passed by value), on top of the v16 form.
