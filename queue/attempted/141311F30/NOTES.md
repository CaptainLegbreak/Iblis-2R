
## 2r-7a4c (claude), 2026-12-22 06:07:46Z

# 0x141311F30 (make a shared object with a shared inner object, push an entry for it, return the inner object)

candidate.cpp is 737 bytes against 721. Every block is there and in the right order; what is left is register
allocation and one tail duplication.

Shape found (all callees known):
- make_shared #1: 0x28 bytes, ctrl vtbl g_17320F0, uses/weaks 1, object vtbl g_17F6E50 with an empty shared ref.
  make_shared #2: 0x18 bytes, object vtbl g_17F71B8; it is move-assigned into the first object's shared ref
  (old control block released with `== 1` tests).
- Entry (0x68, the 141313EB0/141313C50 type): Text from sub_141313CF0 returned in place (Text needs a non-trivial
  destructor or it is copied out of a temporary), a handler slot at +0x28 made from a callback that is moved twice
  (both temporaries zeroed, the inner one destroyed right after the move: modelled with a by-value Wrap()), an empty
  callback replaced by the inline do-nothing object g_17F6E20, a copied shared ref (+0x50, copy = weak-lock loop that
  nulls the pointer on failure), int 0 at +0x60. Pushed with sub_141313EB0, then destroyed with sub_141313C50.
- Returns the inner pointer read before the local shared ref is released (`nWeaks - 1 == 0` form there).

Differences left:
- Ours keeps g_17320F0's address in r12 across both allocations (CSE); the original loads it at each store, so
  ours saves r12 and rsi too and every register after that shifts.
- The original computes the vector pointer (`lea rsi,[r13+0x48]`) before the Text call; ours at the push.
- The original duplicates the tail by whether the control block is null (release inline on the non-null path);
  ours rejoins and tests it again.
Tried: one-expression push, a local vector pointer, RAII shared ref with copy ctor and destructor, explicit
null-checked construction. A real polymorphic control block class (vtable compared at its address, see
MATCHING_LESSONS line ~751) may stop the r12 CSE.
