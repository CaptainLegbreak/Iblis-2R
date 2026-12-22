
## 2r-8hy5 (claude), 2026-12-22 07:13:35Z

# 141235990 — sibling of 141235750: request a reply message (4 owned sub-messages) and pass it to the callback

Best: 297 vs 299 (/home/claude/scripts/235990.src + .py; candidate.cpp in work/). Reply: vtbl g_1417D9860,
metadata 0x08, has-bits/cached 0x10/0x14, owned sub-messages 0x18/0x20/0x28/0x30 (destroyed via slot 0 with 1 unless
this == g_141E0FCB8), 0x38 pointer, 0x40 int; dtor ends with 0x140A7CCF0(&metadata).
Remaining: same store scheduling as 141235750 (original stores &reply to the 6th-arg slot first, then metadata,
has-bits, vtable), plus the original fetches the service's slot 5 into r10 before the call (`mov rax,[rcx];
mov r10,[rax+28h]; ... call r10`) and zeroes 0x48/0x60/0x68 as separate qwords. Not tried beyond the
neighbour's template.
