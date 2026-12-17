
## 2r-lanes0709-esk (esk), 2026-12-16 18:17:47

Object animation update: resolve extra object12F2A0, notify28DB20, compute short base+0x10 minusceilf(float time+0x14 divided40.0f), storeint+0x18 for type3 object atunit+0x10, then tailcall1300B0 with originalfloat. Registry already names1415A72F8 ceilf; constant40.0 read through unchanged CoveredImage guard. Baseline142 B; early-return object accessor144 B vsoriginal145. Explicit setter guard and default-zero GetValue both144 B. Residue concerns repeated type/null guards and split RDI save point; original savesRDI before initial checks and merges computed data pointer differently. No speculative purity annotations or volatile barriers.
