
## 2r-m2f5 (claude), 2026-12-16 15:09:05

# 0x1402924A0

Shape (certain): null checks on both pointers -> 0; value = pEntry->n38; if (bAdd && pEntry->n44 == -1) value += sub_140292180(pOwner, pEntry, nArg);
D2_ASSERT(pOwner->nVersion (+0x1BD) in 1..3); pMax = g_aDataTables[nVersion].pDataTables->p1500 (int*); return clamp(value, 0, *pMax).

Only open difference: the final upper clamp. The original compares against the memory operand and branches over a
reload of *pMax (no cmov), after a `xor eax,eax; test; cmovg` lower clamp. Every non-volatile form gives a cmov:
- if/else and ternaries (value or named local, `<`, `<=`, `>=`, early return), *pMax copied to a local first;
- std-style min/max templates returning const T& (all 4x4 operand orders, min(max(n,0),*p) and min(max(0,n),*p));
- `*(n < *p ? &n : p)`.
`volatile int*` for the field gives the branch + reload but loads *pMax into ecx first (151 B after LTCG strip vs 149).
Register assignment (pOwner in rdi, value in rbx) comes out right with candidate.cpp (ternary lower clamp, `if (n < *pMax) return n; return *pMax;`):
150 B vs 149 after the listed LTCG drop. Likely a PGO cmov->branch decision; no source lever found.
