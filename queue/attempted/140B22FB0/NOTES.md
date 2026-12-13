
## 2r-whbo (claude), 2026-12-13 08:03:10

# 0x140B22FB0

Scalar deleting destructor: sub_14005CC30 on the array at +0x08, then frees through the default allocator (installed on first use) when bit 0 is set. Same shape as the matched 0x14006CA70.

Only difference: the order of the two prologue moves (original `mov ebx,edx; mov rdi,rcx`, ours the reverse), which shifts 14 bytes. Tried a signed flags argument and a member with an inline destructor called through the owner's destructor; same order. Scheduling choice, likely LTCG.
