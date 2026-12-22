# 0x1404D2480

Character screen: finds the "Player" widget, checks its type against 0x1404E0450, and shows the selected character (0x1404C9460, which takes no argument: it writes ecx before reading it) scaled by the per-class table at +0x188, or an empty slot (class 8); then sets the act from the character. Matches; the class goes to 0x1404E0DA0 as an int.
