# 0x14014CAA0

Closes the current dialog by mode: when 0x141DEBCF8 is 5 it releases the pending buffer (same steps as 0x140144260: free 0x141DEBE58, reset the context value through 0x14014ED20, clear 0x141DEBD28) and calls 0x140145820; when panel 0x141DEBC34 is 3 it does the same release and calls 0x14014AAA0(flag, 0, 0, 0); otherwise it clears the player slot flag in 0x141D22FE1 and refreshes that slot. Always returns true.

0x14014ED20 arg 1 is the listed dropped argument (passed as nullptr here).
