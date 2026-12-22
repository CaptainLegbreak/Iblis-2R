
## 2r-cl07 (claude), 2026-12-22 09:51:21Z

# 0x1414B65C0
Tag check: false when the key fixes an input length (+8) and the input's size differs; otherwise computes a tag of
the input with the key bytes [+0x30, +0x38) through 0x1414B5900 (marked middleware; returns a byte vector by value)
and compares it with the expected vector (sizes, then memcmp). The temporary is wiped with rep stosb over its
capacity, freed with 0x14157AA04, and its three pointers are zeroed (16-byte xmm store + qword) -- the image keeps
those stores.
candidate.cpp: passing the call's result straight into an inline Equal() gets the reads through the returned
pointer; left are the layout of the early false (the image jumps to a shared `xor al,al` at the end), register
choice for the input (rdi) and the kept zeroing stores (ours drops them). The callee is library code, so this
function may belong to the same library; it is not marked as such in build/functions.json.
