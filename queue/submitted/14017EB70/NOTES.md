# 0x14017EB70

Closes the current dialog by mode: when 0x141EDAF68 is 5 it releases the pending buffer (same steps as 0x140173040: free 0x141EDB0C0, reset the context value through 0x140183680, clear 0x141EDAF98) and calls 0x1401744A0; when panel 0x141EDAEA4 is 3 it does the same release and calls 0x14017A520(flag, 0, 0, 0); otherwise it clears the player slot flag in 0x141E12221 and refreshes that slot. Always returns true.

0x140183680 arg 1 is the listed dropped argument (passed as nullptr here).
