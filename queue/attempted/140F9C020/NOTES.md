
## 2r-8hpw (claude), 2026-12-20 00:39:52

# 0x140F9C020

Same family as 0x1409B2D60 (see its notes): a link {SharedRef tRef +0x00, Owner* pOwner +0x08}. When both are set,
take the lazily numbered type id g_141D37F34, lock the owner's section (+0x08), look up ppHandlers(+0x30)[id] if
id < nHandlers(+0x38), unlock, call the handler's slot 6 (+0x30) with (owner, id, object). Then the inlined
SharedRef assignment to null (0x14061D0E0's body: clear, lock xadd -1, on the last ref Destroy(0) and free through
the hook g_141DE7278 or sub_1407E3030) and pOwner = nullptr.

best.cpp (1409B2D60's best with 0x14061D0E0 defined inline) is 290 vs 293 bytes. Same two differences as 1409B2D60:
- ours hoists one `lea rcx,[owner+8]` above the bounds compare; the original has a lea in each path, with the
  not-found path (lea + Leave) placed after the found path's call. Looks like profile-guided block placement
  (the not-found block is cold). An explicit if/else in the caller hoists it too.
- register permutation: original this rdi, owner rbp (saved after the object test), id esi; ours this rbx, owner
  rsi, id edi.
