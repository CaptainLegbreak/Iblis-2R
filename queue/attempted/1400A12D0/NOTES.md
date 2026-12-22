
## 2r-m14k (claude), 2026-12-22 13:27:33Z

2r-m14k: the original of the inlined panel body (open / close / toggle). Everything equal but the settings pointer (0x141E11688), which goes to r8 in the original and rcx or rax here. The rest hangs on what the compiler knew about 0x1400A03E0 (which registers it leaves alone; 0x1401557B0 keeps a value in r8 across it): with a stand-in body for it in the unit the register choices move, and its real bytes are not in the image.
