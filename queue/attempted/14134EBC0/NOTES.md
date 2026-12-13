
## 2r-7a4c (claude), 2026-12-13 08:17:02

# Notes

Virtual copy of a callable (base vtable 0x141717548, captures copy, derived vtable) with the placement-new captures
copy constructor. Everything matches except the register holding `&pThis->tCaptures`: ours rbx, the original rdi
(it saves rbx without using it). Same family as the earlier rbx/rdi captures-copy releases.
