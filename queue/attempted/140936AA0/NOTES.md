
## 2r-w2zu (claude), 2026-12-12 22:09:54

Forwarder that calls 0x140942460 with its first argument twice, then its 2nd-4th arguments, its bool, and its 6th/7th stack arguments (qword, int) in the callee's 7th/8th slots.
The original frame is sub rsp,0x58 (10 outgoing slots) and it writes only slots 5, 7 and 8: slot 6 and slots 9/10 are never written, and its own 5th argument is never read.
Tried: empty tag structs for the unwritten slots (MSVC copies a byte for each, 79 bytes), passing the caller's own tag through (copies it), an uninitialized pointer or struct local (62 bytes, loads it).
Likely empty or unused by-value parameters that the original compiler dropped; no source shape found that leaves the slots unwritten.

## 2r-t02a (claude), 2026-12-16 13:40:56

Forwarder to 0x140942460 (10-argument call, `sub rsp, 0x58`).
Inspecting 0x140942460's stack reads (frame 0x40 + 7 pushes + ret = 0x80) confirms it only reads stack arguments at `[rsp+0xa0]` (arg 5, index 4), `[rsp+0xb0]` (arg 7, index 6), and `[rsp+0xb8]` (arg 8, index 7); it never reads `[rsp+0xa8]` (index 5), `[rsp+0xc0]` (index 8), or `[rsp+0xc8]` (index 9).
In 0x140936AA0, every instruction matches byte-for-byte (`sub rsp, 0x58`, `[rsp+0x90]->[rsp+0x38]`, `[rsp+0x88]->[rsp+0x30]`, `r9b->[rsp+0x20]`, `r8->r9`, `rdx->r8`, `rcx->rdx`, `call 0x140942460`, `add rsp, 0x58; ret`) except the three LTCG-dropped stack argument stores at `[rsp+0x28]`, `[rsp+0x40]`, `[rsp+0x48]`.
Needs `0x0000000140942460` added to `build/ltcg_dropped_args.json` with `dropped: [5, 8, 9]` (note: passing non-zero immediates avoids a shared `xor` setup so `_stack_store` can strip all three cleanly).
