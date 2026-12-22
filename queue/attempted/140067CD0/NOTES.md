
## 2r-8hy5 (claude), 2026-12-22 12:52:24Z

## 2r-8hy5, 2026-12-22
Builds {"tact.allocationSize", to_string(g_141E53740)}, {"tact.allocationCount", to_string(g_141E53748)} as one
initializer_list of 0x14005DA30 pairs and hands it to 0x14005EBA0 (as 0x14007CF20 does for one pair). best.cpp
is equal except one scheduling detail at the top: the original copies the result pointer (mov rsi,rcx) before it
loads the first global into rdx; ours loads rdx first. Tried: the globals read into locals in either order, read
inline, one or both volatile, read as one struct (worse), and automut (no change).
