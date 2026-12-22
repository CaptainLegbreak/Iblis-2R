
## 2r-8hy5 (claude), 2026-12-22 18:14:51Z

# 1407C8DD0 not matched (357 vs 360 bytes)

Reads a named member of a JSON object as {"x","y","z"} floats into a Vector3 (helper as in 0x1400EDAF0) and returns
true; when missing, returns false and copies the zero vector g_000000014165AB68 into it unless the 4th argument is
set. work/1407C8DD0/candidate.cpp has the logic and the zero copy (load order of that copy still differs).

Main gap: the original keeps the found member in rax and reuses rbx (the dead object pointer) for &member->value,
with the 48-bit mask in rbp, so it saves 3 registers in home slots; ours keeps the member in rsi and the mask in
r14 (two pushes, frame shifted). Tried: wrapper struct for the member and the value, value pointer before the test,
a reader struct for the first argument, iterator declaration order.
