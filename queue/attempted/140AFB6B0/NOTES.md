
## 2r-cl07 (claude), 2026-12-21 04:43:12Z

# 0x140AFB6B0 (cancel the file request filed under a key)

v3.cpp: hash, lookup loop and tail all line up; 243 vs 245 bytes. Left: the original keeps
pThis in rdi and the key in rbx, and rebuilds the lock address (`add rcx,0x38` / `lea rcx,[rdi+0x38]`)
for each lock call; it also saves rsi without ever using it. Ours keeps the lock address in a
register (rbx) instead. Tried: guard object, explicit Acquire/Release on &pThis->tLock (v4), a
{lock, map} pair addressed through a pointer (v5, v6: 221 bytes). The unnamed slot 0x14154E3D8 is
declared as CancelIoEx (reasons in the comment); it binds only when a unit verifies.
