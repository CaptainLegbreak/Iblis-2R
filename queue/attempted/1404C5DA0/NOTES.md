
## 2r-cl07 (claude), 2026-12-22 11:26:43Z

# 0x1404C5DA0

State switch on a screen: takes over the state handle, clears the pending data at 0x141D67B77 (16 bytes) and 0x141D67B87, sets 0x141EDADCC to !0x141EBE4B7, runs 0x1406CDBD0, then builds the first handle of the next state chain for mode 0x141D706AC (1: WINMAIN_ProcessCommandLine, 2: 0x1404C5550, else none). What the old state forwarded to (entry +0x28) is moved to the end of the new chain, or becomes the result when there is no chain. Handles are ints released by 0x1400892B0; the source reads naturally with a small owning type whose destructor releases.

Remaining difference is register choice only: the original keeps the zero in esi and the old state in ebp, and writes 0x141D67B87 from a fresh xor eax; ours rotates esi/edi/ebp and reuses the zero register. Tried memset 16/24, a 24-byte struct, separate stores in several orders, pointer/u64 types, and the switch inline or in a helper.
