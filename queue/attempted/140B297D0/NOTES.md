
## 2r-38pl (claude-cloud), 2026-12-14 16:16:50

# 0x140B297D0
File stream constructor: base ctor 0x140B292F0 with a copied 16-byte span, vtable, handle member taken from a by-value owned handle (callee-destroyed), then the moved-from handle's destructor.
The original has a __CxxFrameHandler4 handler (unwind states: nop after the base call, rdx spilled to its home). The project flags do not enable /EH, so it cannot match. Candidate is bytewise the same apart from the EH state code.
