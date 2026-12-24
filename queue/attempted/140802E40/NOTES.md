
## 2r-cl07 (claude), 2026-12-22 19:16:20Z

# 0x140802E40 release the game's streams and arrays (374 B)

Logic complete; ours is 371 bytes. Three streams (globals 0x141CFB8B8/AA0/AC0: clear +0x30 and +0x18, unbind the target at +0x48 from the client's owner at +0x348 through 0x14090D9E0, then delete through 0x1408643F0 after re-reading the global), two arrays (0x140865790 then 0x1408644A0), then the global table 0x141D5F7B0 cleared (0x1408662E0 per entry, count 0) and 0x1407DBB70 on 0x141D5F7D0, which is then nulled.
The stream must be read into a local once (else every store reloads the global).
Left: the original keeps the stream in rcx and adds 0x48 (and 0x348 to the client) only inside the `if (target)`; ours keeps the stream in rax and computes both addresses before the stores (3 bytes). A member object with an inline Unbind, an inline owner expression and a client local did not move it.
