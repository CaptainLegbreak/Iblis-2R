
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:02:19

# 0x140F1E070 (copy assignment of a 0xBC-byte object)

Layout read from the copy: two 0x18-byte parts (+0 and +0x18: 8-byte value, then ints at +8, +0xC, +0x10), eight 16-byte blocks copied with movups (+0x30..+0xAF, so 4-float structs, not a float array, which copies element by element), an 8-byte pair copied with movsd at +0xB0 (2-float struct), an int at +0xB8.

Open: in each part the original loads +0, +0xC and +0x8 into rax/r9d/r8d before storing all three, then copies +0x10. A defaulted copy gives movups+movsd per part (POD); making the first field non-trivial (user operator=) gives plain load/store pairs in order (164 vs 172 bytes, candidate.cpp). Also tried: the two ints as an inner {int,int} (copied as one qword), floats at +8/+0xC, a user Part::operator=, and a by-value operator= (it reorders everything). Whatever makes the three loads go first is not found yet.
