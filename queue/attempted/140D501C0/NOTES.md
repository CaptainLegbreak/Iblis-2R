
## 2r-l7c7 (claude-cloud7), 2026-12-13 09:30:26

# 0x140D501C0 (lane 7, chat 2r-l7c7)

Source shape (candidate.cpp) uses the verified Entry_1401EEFF0 / Source_1401EEFF0 types: store the float (0xC0) and
the pointer (0x180), take the entry from pSource->sub_0000000140667940() when bUseSource (0x52) or from tEntry (0x70),
then nOffset (0x16C) = entry.nExtra - (int)fValue.
Blocker: link-time register knowledge. The original keeps `this` in r9 and the float in xmm1 across the call to
0x140667940 (both volatile registers), because LTCG knew that callee leaves them alone. Compiled per unit, ours must
save the float in xmm6 (movaps spill) and `this` in rbx. Needs the matcher to model LTCG's custom register
preservation, or an owner note that this shape can't match per unit.
