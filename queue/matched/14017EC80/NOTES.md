# 0x14017EC80

Closes the vendor dialog: frees the pending buffer 0x141EDB0C0, resets the context value through 0x140183680 (listed dropped arg 1 passed as null) and clears 0x141EDAF98; in mode 5 (0x141EDAF68) calls 0x140174AE0 with the flag; otherwise sends the UI the "VendorPanelMessage"/"ResetToIdle" message (as 0x1400673E0 does), sets panel state 0x141EDAEA4 to 2, clears the player slot flag in 0x141E12221 and refreshes it. Returns true.
