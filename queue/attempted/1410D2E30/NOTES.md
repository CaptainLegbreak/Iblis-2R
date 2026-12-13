
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 12:58:48

# 0x1410D2E30 (lane 4)
Matrix (4 rows of 4 floats) times a 3-float direction, into a hidden-return Vector3: result = sum over i<3 of v[i] * row[i].xyz.
Best: best.cpp. Our /O2 build fully unrolls the 3-iteration loop (152 bytes; operator form 171); the original keeps the loop
(counter 3 counting down, the result written to the return slot every iteration, zeroed with integer stores first).
Probably a PGO-cold function where unrolling was not done; no source form tried keeps the loop.
