
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:05:43

# 0x140406060 (lane 2r-s48u)

candidate.cpp has the right control flow and every load, store and null test in the original order (102 of 103 bytes).
Only register choice differs: retail keeps `this` in r9 (`mov r9, rcx`), the copied value in edx and the missile data in rcx;
ours keeps `this` in rcx, the value in r9d and the data in rdx, which costs one byte. Tried: reading *ppUnit inside each
call (worse), and inline SetFirst/SetSecond helpers (same as candidate). Probably an LTCG register-allocation difference.
