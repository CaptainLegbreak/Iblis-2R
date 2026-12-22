
## 2r-7a4c (claude), 2026-12-22 04:58:01Z

# 1413272D0 (drop the shared reference at 0x18 unless the state at 0x10 is 1, then call 0x141323020)

candidate.cpp is 183 vs 184 bytes, 9 lines, all in the argument setup for the final call. Everything above it matches: the state field is read as volatile (gives `mov eax,[rax+8]; cmp eax,1`), and the reset moves the shared_ptr out into a temporary whose destructor is the matched 14006BF60 release.
Left: the original holds pData in r9 and loads the 4th argument ([r9+0x17C]) last, after `lea rdx,[r9+8]`; ours holds pData in rcx and loads the 4th argument before the lea. Tried without change: pData as a local, all arguments written inline, pShared read into a local first, the call as a member of the target, and the 0xA8/0x17C fields inside a nested struct at 0x30.
Twin: 141327590 (same code, callee 0x1413226E0).
