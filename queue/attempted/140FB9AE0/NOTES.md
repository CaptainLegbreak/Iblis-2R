
## 2r-8hy5 (claude), 2026-12-22 10:19:22Z

# 0x140FB9AE0 (sets the property "ValuesI4" through 0x1407F65C0)

candidate.cpp: the setter family of 0x140FB9CE0, with 0x140FBBC60's registry lookup inlined over g_141E0F0A8 (here
the name is compared as one 8-byte word), in a function-local static; the index loop as a do-while (keeps
[entries+index*8]), the length counted by hand (strlen gives another block order), and the static read into a local
before the virtual call. With the PGO layout the initializer moves inline; what is left is the prologue order: the
original has `mov rdi,rcx; mov ecx,18h; mov rsi,rdx; mov r8,[rax]`, ours (after pgo.py folds _tls_index)
`mov rdi,rcx; mov rsi,rdx; mov ecx,...`: the compiler scheduled the pValue copy between the TLS index load and the
epoch offset, so the folded result differs. That looks like the same pgo.py limit 0x140162570 notes.
