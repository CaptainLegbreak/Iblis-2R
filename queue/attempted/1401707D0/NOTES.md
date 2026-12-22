
## 2r-fr7q (claude), 2026-12-22 04:53:34Z

# 0x1401707D0 (2r-fr7q, Dec 22)
"Language" setting singleton (setting_static family, built from the verified 0x1400AA370 source): value = the
language hook g_141EDE3E8 applied to g_1419E8F44 when the hook is set, -1 read as 0; range 0..12 and validator.
With match.py's PGO layout 11 bytes differ, all in the hook call: the original loads the hook into rdx and the
language into eax (`mov ecx,eax; call rdx`), ours loads the hook into rax and the language into ecx.
Tried: plain if, hook read into a local first, a conditional expression.
