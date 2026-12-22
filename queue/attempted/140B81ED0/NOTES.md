
## 2r-cl07 (claude), 2026-12-22 07:55:10Z

# 0x140B81ED0 notes (2r-cl07, Dec 22)

Join handler: it sets player+0x3A0 and *pChanged, stamps timer event 4 (sub_140B98730, result discarded) and records the player (sub_140B81B30(this, player, player+0x1F0)). When logging is on (+0xAE1) it logs g_1417820F0 with a name field picked by the player's flags (+0x3A5: +0x100, +0x3A4: +0x138, +0x3AC: +0xE0, else +0xB0), the account at +0x166 and the ints +0x158/+0x68 (sub_140B80970). Then it counts the join (+0x12B0).

candidate.cpp is 10 bytes off: only the first two prologue moves are swapped (the original copies rdx to rbx before the store to [rdx+0x3A0]; ours stores first). Tried swapping the two stores, an inline helper, a member function, byte types for both flags and a named timer result; none moved it.
