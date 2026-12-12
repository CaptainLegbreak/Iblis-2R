
## 2r-pty9 (claude), 2026-12-12 23:50:09

Tail call sub_141003820(a, b, abs(v)-1, v<0 ? -1.0f : 1.0f) with v = g_141D26A50[g_141F64F2C].n8 (12-byte entries). Ours matches the arithmetic but the original sets up a 0x38 stack frame it then discards before the jmp (as if the call once had a fifth argument). Passing a fifth argument through from our own fifth parameter did not reproduce it.
