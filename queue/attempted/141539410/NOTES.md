
## 2r-m2zg (claude), 2026-12-22 08:28:23Z

SHGetFolderPathW through a cached shell32 handle, then folder + "\" + file in LocalAlloc memory (0x1415DC9A8 = LocalAlloc).
Same library as 0x14153AFE0 and 0x141539560, and the same residue: the first wcslen starts with `or rax,-1`, the size form,
which opt:s would give but the owner closed (AGENTS.md). Otherwise the candidate has the original's calls and loops; szResult / pfnGetFolderPath are in rsi / rdi,
the image has rdi / rsi, and the image keeps the first `return nullptr` in place (`jne; xor eax,eax; jmp`).
