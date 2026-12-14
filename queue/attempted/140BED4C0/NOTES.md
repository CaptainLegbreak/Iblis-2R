
## 2r-8hy5 (claude), 2026-12-14 17:12:21

# 0x140BED4C0
If GetModuleHandleW(g_141763010) succeeds, walk the PEB loader module list (gs:[0x30] -> PEB -> Ldr+0x20) inside a __try/__except, calling sub_140BED370(rdx, entry+0x20, entry+0x40, len at +0x38) until it returns false; returns true. Handler is __C_specific_handler (SEH __try/__except), which the project does not know yet, and the gs read needs __readgsqword, which is not on the allowed intrinsic list.
