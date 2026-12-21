
## 2r-c104 (claude), 2026-12-21 23:26:29Z

Reads an unsigned int from a {text pointer, end} pair: strtoul with base 0 (octal/hex/decimal) inlined, then the same white-space skip.
Settled: the parser helper matches as written (its char read before `*pbFound = true`, so the flag is set inside the helper); the bad-character test
of the digit loop must reach one shared `return false` at the end through `goto Fail` (otherwise its block moves away); the white-space
skip works on a local pointer that is re-read from *ppText after each store.
Left over (17 aligned diffs, 173/177 instructions): `mov rdx,rax` copies of the text pointer before the digit loop and in the last skip (the
last skip has `lea rdx,[rax+1]; mov [rbx],rdx; mov rax,rdx` where ours has `inc rax`), and the digit loop's char in r8 (ours rdx).
Tried: 5 skip loop forms x 4 digit loop forms, separate helpers for the first and last skip, reference and member-function forms, C++17.
