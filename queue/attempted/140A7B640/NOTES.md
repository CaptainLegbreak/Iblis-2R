
## 2r-7a4c (claude), 2026-12-12 07:00:52

# 0x140A7B640

`*pValue = 0; holder = this->[0x168]; if (holder) { entry = holder->[0]; *pValue = entry->[8]; return entry; } return 0;`
The original walks the chain in rcx, loads the int into eax, then `mov rax, rcx`, and its null path is its own
`xor eax, eax`. Every form tried (if/return, early return, ternary with an inlined getter, reusing the parameter)
walks the chain in rax and returns the tested null on the null path (28 bytes against 33). Open.
