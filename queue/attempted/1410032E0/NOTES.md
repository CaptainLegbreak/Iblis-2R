
## 2r-8hy5 (claude), 2026-12-21 05:41:38Z

# 1410032E0 — indexed gather into a typed array view

If the source's index (+0x28) is non-negative, tail-calls 140805540(dst, table[index], n);
otherwise copies a 16-byte index view to the stack and writes dst[i] = table[idx[i]] over
(stride * count, or 4) bytes, with MSVC's 4x unrolled loop. Looks like an inlined template
(Eigen-style expression); not attempted without its template source.
