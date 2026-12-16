
## 2r-m2fd (claude), 2026-12-16 15:41:48

# 0x140C52D70 (copy-assign: head u64, Inner via sub_140088E90, optional<8-byte> at 0x120/0x128)

Closest (4 bytes): candidate.cpp. Optional value must be an 8-byte *struct* (two ints) and the assignment must copy
the source optional into a local (`Optional tOther(other);` with a user copy ctor), then
`if (tOther.b && b) assign; else if (tOther.b) {assign; b = true;} else if (b) b = false;`.
That reproduces the frame (sub rsp,0x30), the uninitialised [rsp+0x20] load and the whole body.
Only remaining diff: original saves rbx at [rsp+0x18] (entry home slot 3); ours at [rsp+0x8].
So the original has something occupying home slots +8/+0x10 (a second eliminated local/temp?).
Tried: u64 value (SROA, 145-152 B), by-value operator= param (145 B), explicit uninit scalar local (home slot,
frame 0x20), member Object::operator=, C++17. None moved the rbx slot.
