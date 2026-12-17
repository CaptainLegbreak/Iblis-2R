
## 2r-lanes0709-esk (esk), 2026-12-17 11:21:20

3 scratch probes233/241/233 vs234. Actual generic X/Y switches already align all downstream fields and NEG/SBB/BX4flag conversion. Difference resides first AI getter/clamp: native retains AIpointerRDX and CMOVB ECX/EAX cap77, source AIpointerRCX with branch/MOV EAX77. Initial direct ternary233, stdmin77/intstate241, stdminunsignedstate/77U233. Native original state still forwarded unchanged to seven-arg target; stored AIstate only clamped. Need actual AI accessor/clamp type boundary, no parameter spoofing.
