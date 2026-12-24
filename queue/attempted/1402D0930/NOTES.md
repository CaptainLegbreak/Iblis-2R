
## 2r-l35k (claude), 2026-12-24 03:07:04Z

# 0x1402D0930 notes (2r-l35k, 2026-12-24)

Moves an item's quantity (stat 70) onto the stack it joins in the player's inventory (0x140240250), capped at the
stack's maximum (0x14022B9A0), via ITEMS_ChangeQuantity (0x1402D4390), takes it off the item (0x14020E6B0), reports
the item's new quantity (0x1403122E0) and returns whether all of it fitted.

- candidate.cpp: once the two dropped-argument setups are stripped, 7 bytes differ at +0x197, in the setups of the
  last call: original `mov rdx, rdi` then `mov [rsp+0x20], eax`; ours the other way round. Same kind of swap as in
  0x1402E7500 (see its NOTES), also next to a dropped r8/r9 argument of the same packet sender family.
- Two dropped arguments, neither in build/ltcg_dropped_args.json yet, so this needs two verifier entries before it
  can be submitted even once it is equal: 0x1402D4390 argument 0 (pGame; rcx is left as the call to 0x14022B9A0
  left it) and 0x1403122E0 argument 2 (nOwnerId; r8 is not set). Pass nullptr / 0 for them as candidate.cpp does:
  passing pGame keeps it alive in r15 and changes every register.
- `nMaxStack < nTotal ? nMaxStack : nTotal` gives the original's cmp/cmovl order (the `>` form flips it).
- Tried for the swap, no change: the new quantity in a local first, the client in a local, casts on the 5th and 6th
  arguments, 70 / the new quantity / a large constant / bAll for the dropped argument (some are worse), an
  uninitialised local for it (worse), and a 4.5-minute permute walk (it does not strip dropped setups, so it scores 30).
