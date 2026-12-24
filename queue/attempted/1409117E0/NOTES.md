
## 2r-7a4c (claude), 2026-12-22 18:49:19Z

# 0x1409117E0 notes

Finds the mesh table's attribute whose key (+0x14 in the 24-byte entries at base+0x28, count +0x30) equals
g_141D642E0 (default index g_141C48F60), takes that attribute's slice (0x140911CF0), then for each output element
resolves (value, flag) through 0x140912020(g_1418BE870 + 0x11180, &second, &first, value, flag) and stores the pair
{first, second}. The flag comes from the flags span when it is not empty.

best.cpp matches everything but register choice: the key/count of the inlined find loop (original eax/r9d, cl r9d/edx)
and the `i * stride` multiply (original mov eax,i; imul eax,stride; cl the reverse). Two things that did matter:
no zero-init of the slice (the original passes an uninitialised hidden return), and reading the slice fields inside
a guarded do-while (the original hoists them after the count check, which cl only does from locals). Tried: compare
order, explicit count local, key local, base-taking finder, multiply operand order. Callee 0x140912020 is open.
