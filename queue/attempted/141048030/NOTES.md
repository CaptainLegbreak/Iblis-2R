
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:18:35

# 0x0000000141048030

A member returning (via hidden pointer) the first and last float of the array at 0x18 with count at 0x20, or zeros
when empty. The original builds the 8-byte result in a stack local under the /GS cookie (`mov qword [rsp],0` for the
empty case, two movss otherwise), then copies it out with movsd through `lea rcx,[rsp]`.
Every form tried scalarises the local and has no cookie: a struct with float[2], a local float[2] with a reinterpret
return, memset/memcpy, a union with unsigned char[8]. The local must be a /GS buffer (a char array in a struct per
MATCHING_LESSONS) whose address escapes into an inlined copy. Next idea: a struct with a char pad or a class with a
user copy constructor that takes a reference.
