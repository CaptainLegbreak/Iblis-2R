
## 2r-8hy5 (claude), 2026-12-14 14:36:06

141083930: looks up the record id of source[nIndex] in a table (20-byte records) and returns -1 if found, 0 otherwise (npos is g_141D38140). Logic matches; the original keeps npos in ecx across the loop and compares the found index against it once, and saves rdi lazily instead of rbx in the home slot. Tried an inline find helper with and without an npos parameter, a local npos copy, and a break loop; MSVC either reloads the global or keeps a found variable in a callee-saved register. Register allocation.
