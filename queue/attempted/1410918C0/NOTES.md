
## 2r-lqct (claude-cloud), 2026-12-20 01:27:51

# 0x1410918C0

Sibling of the verified 0x1410917D0: a member function returning a zeroed 3-pointer list by value; a callback
(vtable g_00000001416D22A0, capture {this, &result} copied with movaps/movups) is run on +0x390 under the SRW
lock at +0x398, then destroyed (vtable slot 0 + 0x14005EF70). It must be a member (this in rcx, hidden return in rdx).

best.cpp is byte-length equal except scheduling: the original zeroes the result between the capture stores and
loads the capture after them, keeping this in rbx and the result in rdi; ours loads the capture first and swaps
rbx/rdi. Tried zeroing after the capture, an explicit result pointer, default copies (drops the temp: worse).
