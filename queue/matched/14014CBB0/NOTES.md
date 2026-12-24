# 0x14014CBB0

Closes the vendor dialog: frees the pending buffer 0x141DEBE58, resets the context value through 0x14014ED20 (listed dropped arg 1 passed as null) and clears 0x141DEBD28; in mode 5 (0x141DEBCF8) calls 0x140145E40 with the flag; otherwise sends the UI the "VendorPanelMessage"/"ResetToIdle" message (as 0x1400621F0 does), sets panel state 0x141DEBC34 to 2, clears the player slot flag in 0x141D22FE1 and refreshes it. Returns true.
