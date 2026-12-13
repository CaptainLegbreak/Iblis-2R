
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:15:22

# 0x00000001410F1920

best.cpp reproduces every instruction (frame 0x40, the `test eax,0xFFFFFF00` / `test eax,eax` range check written as
`!(n40 & 0xFFFFFF00) && n40 != 0`, the member Find returning a 0x20-byte struct through rdx) except the last call:
the original tail-jumps to sub_141135830 after reading the result from [rsp+0x20]; ours calls and returns.
Tried: named local, local in its own { } scope, temporary (`Find(k).pNode`, reads through rax instead), temporary
bound to a const& helper (rax again), const& local, explicit out-parameter member (still call). Probably LTCG saw
Find's body and proved the result's address does not escape, which a single unit cannot. Untried: return types other
than int/bool/unsigned/void* make no difference; __declspec(noalias) on Find (not source-plausible).
