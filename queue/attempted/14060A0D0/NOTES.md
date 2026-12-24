
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:28:51Z

# 0x14060A0D0 (lane 2, 2r-s48u)
Panel message handler: on an input message (type hash of "nputMessage") to a toggleable panel (+0xA39), a right
click, or with the controller flag g_141DCF25F a controller action 7 while the UI has not consumed input, flips
+0xA38 and marks the UI (+0xB8) consumed; everything else goes to the base handler 0x1405F7FA0.
Best: 10 bytes differ, only rbx/rdi: the original keeps this in rbx and the UI pointer in rdi; ours the other
way. Tried a member function, the UI local declared before the hash, a separate this local, toggle spelling.
