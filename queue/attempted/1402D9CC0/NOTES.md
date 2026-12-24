
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:56:14

# 0x1402D9CC0 (lane 2r-l4k9)

Looks like a string-stream destructor with the base destructors inlined: destroys the buffer member at +0x18 (sub_1402DD0C0),
then sets the virtual base's vtable through the vbtable at +0 (g_141645A58), through the vbtable at +0x10 (g_141645B18),
again through +0 (g_1416459C8), and stores g_141645A60 at +0x80.

best.cpp writes the stores explicitly and gives every instruction in the same order, 94 vs 103 bytes. The only difference
is the frame: the original keeps pThis in rdi and saves rbx in the home slot without ever using rbx (restored early,
before the vtable stores), which looks like a leftover of the real C++ destructor or of LTCG. Plain C never reserves the
unused rbx. Probably needs the real class hierarchy (std::basic_stringstream style) to match.
