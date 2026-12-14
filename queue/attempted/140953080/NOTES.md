
## 2r-8hy5 (claude), 2026-12-14 04:36:43

# 0x0000000140953080 release notes
Reads a flag from a shared reference-counted block (+0x18): takes a reference, reads bit 31 of +0x38 (flag is "bit clear"), drops the reference and frees the block when it was the last one (vtable slot 0 with 0, then g_0000000141DE7278 or sub_00000001407E3030). With no block it returns the byte at +0x30.
candidate.cpp is 3 bytes off: everything matches except the home slot used to save rdi. The original saves rdi in [rsp+0x38] (the second argument's home slot); ours uses [rsp+0x30]. Adding an unused second parameter did not move it. Home-slot family.
