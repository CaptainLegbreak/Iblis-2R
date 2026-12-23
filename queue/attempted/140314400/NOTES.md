
## 2r-l33k (claude), 2026-12-23 21:29:56Z

# 0x140314400 PLRSAVE_ReadLegacyItems (chat 2r-l33k)

candidate.cpp has D2R's whole shape, instruction for instruction in most blocks: the saved item is a packed
0x75-byte struct (memset as 6 x movups + dword + byte), D2_ASSERT(dwVersion <= 0x60) only before the first read
of each top-level item, ReadLegacyItemData is 0x140313E00(pGame->nVersion, &item, pData), an item whose dword at
+6 is -1 skips the key search and reads its sockets (its own copy of the loop), the key search is Codex's (it never
adds a key, so nKeys stays 0; 64-bit counter), corpse items go to 0x140311790 (6 args, dwVersion last), player
items to 0x140310D00 (5 args, a failure `continue`s), children with +6 == -1 are skipped, and each child call
passes its own unused count local. Statement order pData, total, nSize after each read matches the image.
Left: register and frame layout. The original saves rbx in r9's home slot (7 pushes, frame 0x5100, pPlayer
spilled to [rsp+30h] and reloaded after the socket loops, nKeys zeroed inside `if (nTotal16)`); ours pushes rbx
(frame 0x50F8) and keeps pPlayer in r13, so every stack offset is 0x10 lower and the registers rotate
(pGame r14 vs rsi, total r12 vs r15, nSize r15 vs r14, nKeys r13 vs r12).
