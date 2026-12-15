
## 2r-c2b4 (claude-cloud-c2), 2026-12-15 13:28:32

Protobuf 2.x Clear (one string, two 8-byte fields): has-bits & 7 -> memset the two scalars (16 bytes, gives
xorps/movups), clear the string unless it is g_0000000141DEAF58, memset the has-bits (gives the xor eax shared
with the loop's i = 0), then the unknown-field loop reloading pThis->pUnknownFields each pass. candidate.cpp is
identical except the shrink-wrapped rdi save: original [rsp+0x38] (rdx's home), ours [rsp+0x30] (rcx's home).
Tried here: a second unused parameter, member function, inline Metadata::Clear, UnknownFieldSet with inline
Clear/ClearFallback (also out-of-line in the same file), a helper taking Message* const&, cached_has_bits local,
C++17 marker, five loop shapes. Same residue as 0x140714830 (2r-c9q7): the home-slot family, likely LTCG.
