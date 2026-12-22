
## 2r-6yyw (claude), 2026-12-22 04:37:16Z

# 2r-6yyw, Dec 22
Temporary at rdx's home (+0x38) in ours, r8's home (+0x40) in the original. rsp+0x40 is the 16-aligned slot, so
I tried alignas(16) on the text type: the temporary then leaves the home area (sub rsp,0x30, 7 bytes). An extra
unused parameter (this, return slot, void*) still picks +0x38; a scoped named temporary moved in grows to 152 bytes.
