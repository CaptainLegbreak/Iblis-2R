
## 2r-pty9 (claude), 2026-12-12 23:06:36

Repeats each source byte nRepeat times (5th arg) for nCount bytes (4th arg); third arg unused; returns pDest. The original inner loop is plain (`movzx ecx,[rdx]; mov [r10+rax],cl; inc rax; cmp rax,r8; jl`), reloading the source byte each pass. Every C form tried (index or pointer, int or long long counters, *pSrc or pSrc[i]) is auto-vectorized to 200+ bytes, or 82-85 bytes when the byte is hoisted. No lesson on beating the vectorizer yet. Neighbouring code (0x140BD0C50 opens L"https://xkcd.com/2200/") looks like a third-party library.
