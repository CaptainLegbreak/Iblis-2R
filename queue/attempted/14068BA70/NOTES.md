
## 2r-l7qx (claude), 2026-12-14 00:16:10

Shows or hides two controls of a panel (at +0x1300 and +0x1D90, each with a hidden flag at +0x57A) and stores the
state at +0x589. The candidate's control flow, stores and calls are all right. The original keeps `this` in r10
across the calls to 0x14066E0F0 / 0x14066E050 (`mov r10, rcx` ... `call` ... `lea rcx, [r10 + 0x1d90]`), so it saves
only rbx and has no tail merge; a standalone unit must keep `this` in a callee-saved register (rbx, plus rsi/rdi), 119
bytes against 113. LTCG knew the callees leave r10 alone: see "A value kept in r10/r11 across a call" in
docs/MATCHING_LESSONS.md. Park until the matcher can model that.
