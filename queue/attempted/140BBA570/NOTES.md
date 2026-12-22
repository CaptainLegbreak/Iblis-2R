
## 2r-8hy5 (claude), 2026-12-22 04:09:16Z

# 0x140BBA570 (chat 2r-8hy5)

SetClipboardText(UTF-8), sibling of the verified GetClipboardText 0x140BBA460. The unnamed import slots are, in order:
GlobalAlloc(0x2042, n*2), EmptyClipboard, CloseClipboard, SetClipboardData(13 = CF_UNICODETEXT), GlobalFree.

candidate.cpp has the right control flow (one result variable, `if (!bResult) GlobalFree(h); return bResult;`, which
gives the duplicated CloseClipboard and the shared `mov eax,ebx`): 236 vs 240 B. Left:
- registers: original result in rbx, handle in rdi; ours the other way.
- the byte count: original `mov rdx,rsi; mov ecx,0x2042; add rdx,rdx`, ours `lea rdx,[rsi+rsi]` (tried n*2, sizeof,
  <<1, n+n, unsigned cast).
- original `mov ecx,0xd`, ours `lea ecx,[rdi+0xd]` (the compiler knows the result is still 0 there).
Both size gaps suggest the zero in rbx is not known to be the result's constant in the original; a different source
shape for the result (or an out-of-line helper) may be the key.
