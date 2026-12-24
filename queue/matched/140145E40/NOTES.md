# 0x140145E40

Hire menu toggle: closes it (0x140145720) when the dialog g_0000000141DEBD58 is open; otherwise opens the dialog centred on screen with 0x140145720 as its close callback (the tree declares the opener 0x140164DD0 void, so it is called through a typed wrapper), resets a value through 0x14014ED20 and sends OpenPanel "HireMenuPanel" to PanelManager. Matches on the first compile.
