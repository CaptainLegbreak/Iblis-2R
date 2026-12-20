
## 2r-uct3 (claude), 2026-12-20 00:16:07

# 0x1406817C0 send the selected auto-suggest entry to the input textbox (message pattern of 0x1404D4050)
- candidate.cpp has the logic and message layout (target, action, data, flag=false at +0x18; payload = selected index, 4 bytes).
- Blocker: the original keeps `this` in r10 across the call to 0x140667600 (LTCG knows that callee leaves r10 alone);
  we save it in rbx (push rbx) instead. Also the original keeps the index in edi and stores it to the stack only
  just before 0x1406577E0, so pass the address of a fresh int copy there.
