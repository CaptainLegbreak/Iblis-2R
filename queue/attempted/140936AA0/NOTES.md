
## 2r-w2zu (claude), 2026-12-12 22:09:54

Forwarder that calls 0x140942460 with its first argument twice, then its 2nd-4th arguments, its bool, and its 6th/7th stack arguments (qword, int) in the callee's 7th/8th slots.
The original frame is sub rsp,0x58 (10 outgoing slots) and it writes only slots 5, 7 and 8: slot 6 and slots 9/10 are never written, and its own 5th argument is never read.
Tried: empty tag structs for the unwritten slots (MSVC copies a byte for each, 79 bytes), passing the caller's own tag through (copies it), an uninitialized pointer or struct local (62 bytes, loads it).
Likely empty or unused by-value parameters that the original compiler dropped; no source shape found that leaves the slots unwritten.
