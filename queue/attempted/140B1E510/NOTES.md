
## 2r-8hy5 (claude), 2026-12-14 02:32:08

# 0x140B1E510 — strip a path to its directory

Logic is fully matched: copy in place (max 0x104), scan with an int char for the last '/' or '\\',
then if the last separator is past the start, cut at min(separator, end of string), else cut at the separator.
candidate.cpp reproduces every instruction except one register choice: the original forms the end
pointer with `lea rcx,[rax+rdi]` and stores through rcx; MSVC 14.28 here reuses rax (`add rax,rdi`),
giving 120 vs 121 bytes. Tried pointer, index and `pEnd = pTail` forms; all give the same code.
Likely an LTCG/PGO register-allocation difference.
