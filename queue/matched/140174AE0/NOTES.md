# 0x140174AE0

Hire menu toggle: closes it (0x1401743A0) when the dialog g_0000000141EDAFC8 is open; otherwise opens the dialog centred on screen with 0x1401743A0 as its close callback (the tree declares the opener 0x1401A0330 void, so it is called through a typed wrapper), resets a value through 0x140183680 and sends OpenPanel "HireMenuPanel" to PanelManager. Matches on the first compile.
