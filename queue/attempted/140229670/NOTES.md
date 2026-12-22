
## 2r-m14k (claude), 2026-12-22 13:27:46Z

2r-m14k: same length, one instruction moved: 'lea ecx, [rsi+5]' before 0x1400A0460 is first in the original and third here. The rest hangs on what the compiler knew about 0x1400A03E0 (which registers it leaves alone; 0x1401557B0 keeps a value in r8 across it): with a stand-in body for it in the unit the register choices move, and its real bytes are not in the image.
