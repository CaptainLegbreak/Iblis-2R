
## 2r-7a4c (claude), 2026-12-22 08:47:04Z

# 1406CC010 dock position from MainMenuPanel / LobbyChatPanel

best.cpp (g.cpp shape) matches the fast path and the shrink-wrapped saves.
- Point copy must be memberwise (SetPos helper) to get the two dword stores.
- Lookups must be written as `if (g) { pMain = Find(..); if (g) pLobby = Find(..); }` with nullptr-initialised locals; ternaries hoist `xor edi,edi` to entry and kill the shrink-wrap.
Remaining diff: when g is null on the slow path, our compiler sees both panels are null and jumps straight to the exit. The original does `mov rsi,rdi` (pMain = 0) and runs both visibility checks, and saves rsi before the first `test rcx`.
Tried: ternaries, inline FindPanel helper (ternary / if / early return), nested and flat ifs, `pMain = pLobby` init, ternary visibility checks, else-if form.
Next idea: the lookups may be an LTCG-inlined helper from another unit, so threading was not done; try a cross-unit helper if the tool supports it.
