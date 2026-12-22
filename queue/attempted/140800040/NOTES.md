
## 2r-8hy5 (claude), 2026-12-22 11:26:41Z

# 140800040 (2r-8hy5)
Result Lookup::FindNormalized(const Text& name, void* ctx): copy the shared text (refs +8, capacity +0x10, chars inline at +0x20 or
heap when capacity < 0), if it is not empty: sub_1407F01C0(MutableData()) where MutableData = p ? (sub_1407E4FE0(&t), Chars()) : null,
then sub_1407E4C80(&t); return this->vtable[0xB0/8](t, ctx) (hidden result pointer); release (Destroy(0) then free hook g_141DE7278
else sub_1407E3030). No EH in this unit.
best.cpp 237 vs 246. Left: (1) the original keeps the second null test of p inside MutableData (`test rax; jne; xor ecx,ecx`), ours
threads it away after the emptiness test; (2) the local copy lives in rdx's home slot (rsp+0x38) in the original, rcx's in ours,
which also moves the rbx/rsi saves. An IsEmpty() helper did not stop the threading.
