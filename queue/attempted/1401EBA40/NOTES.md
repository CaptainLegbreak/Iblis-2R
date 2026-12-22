
## 2r-8hy5 (claude), 2026-12-22 10:09:01Z

# 0x1401EBA40 (bank panel: step to the next or previous page, wrapping when asked, refresh on a change)

candidate.cpp: `if (sub_1401EA0F0(root) != true) return;` (gives the original's `cmp al,1`); the page count from the
player's shared storage (0x14027D6D0 then 0x140285C60) when 0x1401EBB30 says the shared tab, else 0x140285710 (with
the player looked up first, as in 0x1401EB9D0); the page slot is +0x170 (shared) or +0x168 in the widget (declared as a
separate BankPages struct, since Widget has pointers there); next: page+1, past the last → bWrap ? 0 : last; previous:
page-1, at 0 → bWrap ? last : 0; on a change store it and call 0x1401EA160(root, player). 231 vs 230.
Left: register choice (original: root in rdi, last in rbx saved late, offset in ecx with `lea rdx,[rcx+rdi]`; ours
root in rbx, last in rdi) and the select's register for the result. Tried ternaries, nested ifs, an in-place
`if (!bWrap) nLast = 0;`, a member pointer for the slot.
