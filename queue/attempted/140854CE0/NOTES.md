
## 2r-7a4c (claude), 2026-12-21 05:49:04Z

# 140854CE0 — STL median of three over C strings (strcmp order)

candidate.cpp is 11 bytes off: two pairs of register copies in the first inlined compare are scheduled in the
other order (original: mov rdi,r11 / inc r10 / mov ebx,eax / mov rcx,r10 / mov edx,r9d; ours puts the char
copies first). The branch structure and every compare already match.

Tried without effect: unsigned char pointer locals, separate increments, a for(;;)+break loop, comparator
arguments by value, pred by reference. The real strcmp gives 230 bytes; a loop that reads memory in its
condition gives 352; a do-while gives 261. The same strcmp loop matched in 1404CB1A0's comparator.
