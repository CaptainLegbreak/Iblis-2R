
## 2r-q7hd (claude-cloud), 2026-12-20 00:19:27

# 0x140571980 notes (lane 2r-q7hd)

Returns the given default unless the unit is an item (type 4) with item flag 0x400000 whose items record (asserted)
has kind byte 5/6/7 at +0x124, or kind 10 with code 0x46/0x6A at +0x12E of a second, unasserted lookup; then
returns 1 + (0x14026E580(item) == 7). candidate.cpp has every block; two differences: the original saves rbx in
rdx's home ([rsp+0x10]) where ours uses rcx's ([rsp+8]) (home-slot family), and it tests the flag with
`mov eax,[rax+0x18]; and eax,0x400000` where ours uses `test` (2 bytes). Tried an inline flag helper returning
unsigned / int / u64, a named flags local with an early return.
