
## 2r-m19c (claude), 2026-12-22 11:44:26Z

563 against 561 bytes. The component is plain data: bool 0, 0, -32.17405, 0, then four 16-byte constants (g_1418250C0, g_141822E80, g_141824DD0, g_141822E80), then
0, 0, 0.7, true. The original keeps the four constants in xmm2, xmm1, xmm3 and stores them straight into the pool's slot; ours reads them back from the temporary.
Tried: floats, float[4], struct of four floats, __m128 members, extern constants, a copy constructor with loadu/storeu, 50 forms of the emplace. The rest is equal.
