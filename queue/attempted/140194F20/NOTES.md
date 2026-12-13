
## 2r-whbo (claude), 2026-12-13 07:13:07

If the flag at 0x141E14970 is set, 0x141E14948 is -1 and the unit id at 0x141E14920 is set, looks the unit up (sub_14006DD30(id, 0)) and, if found, tail-calls sub_140194EB0(sub_140073B10(g_141EBE5EC), 8, unit).
The original never moves sub_140073B10's result into rcx before the tail call: LTCG knows the callee leaves its result there (or that sub_140194EB0 ignores its first argument). Ours adds `mov rcx,rax` (3 bytes). Not reachable without LTCG.
