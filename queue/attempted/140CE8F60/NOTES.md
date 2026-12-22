
## 2r-c104 (claude), 2026-12-22 22:45:55Z

19 steps away by contrib/permute (41 before): what helped is passing the bucket count of 0x140086D30 as a one-member class, the allocator read twice through an inline
Allocate, and the search written as an entered do-while. Left: this in r15 and the link in rdi (the original the other way round), `and rax, rcx` with the hash
first, and the kept bucket in rcx's home slot (+0x60) where ours takes r9's (+0x78). Tried: extra uses of this and of six locals at every statement, five forms of
the index, a free function with the first argument as a slot for the bucket, 17 minutes of walk.py. The five copies (0x140CE92C0, 0x140CE9460, 0x140CE9600,
0x140CE97A0, 0x140CE9940) differ only in the name's string.
