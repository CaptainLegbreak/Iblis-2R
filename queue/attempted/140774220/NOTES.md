
## 2r-l34k (claude), 2026-12-30 10:04:33Z

756 of 771 bytes. Left: the original loads the length into esi (the trimmed length) and copies it to r11d (the old length), and stores the old
length to [rsp+88h] again in the loop's preheader; the overlap test before the in-place path compares both ways in ecx with one shared cmp.
Tried: every order of the five locals, references and one-member structs, helpers for both trims, four forms of the overlap test, C++17.
