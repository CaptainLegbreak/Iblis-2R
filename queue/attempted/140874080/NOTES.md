
## 2r-cl07 (claude), 2026-12-22 19:16:20Z

# 0x140874080 release the game's streams and arrays (374 B)

Logic complete; ours is 371 bytes. Three streams (globals 0x141DEAAB8/AA0/AC0: clear +0x30 and +0x18, unbind the target at +0x48 from the client's owner at +0x348 through 0x140980580, then delete through 0x1408D58F0 after re-reading the global), two arrays (0x1408D6C90 then 0x1408D59A0), then the global table 0x141E4EA60 cleared (0x1408D77E0 per entry, count 0) and 0x14084CCB0 on 0x141E4EA80, which is then nulled.
The stream must be read into a local once (else every store reloads the global).
Left: the original keeps the stream in rcx and adds 0x48 (and 0x348 to the client) only inside the `if (target)`; ours keeps the stream in rax and computes both addresses before the stores (3 bytes). A member object with an inline Unbind, an inline owner expression and a client local did not move it.
