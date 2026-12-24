
## 2r-7a4c (claude), 2026-12-22 03:20:02Z

# 1412F3230: if the owner's flag at +0x2F9 is set, sends a request through the client at +0x10
# (14137FAA0) with an empty named target (vtable 0x14170DFC0, an empty inline string, a zeroed
# pointer at +0x30) and a handler that captures the owner (vtable 0x1417136C8), then destroys both

candidate.cpp (memset form): 198 bytes against 203. All the logic matches.

What's left is how the target is zeroed, and where the two locals sit on the stack:
- Original: byte `aBuffer[0]=0`, a separate unaligned `movdqu [buf+1]` covering buffer bytes 1..15
  plus the first byte of +0x30, then an explicit qword store of 0 at +0x30. The target sits at
  rsp+0x20 and the handler at rsp+0x58.
- Value-initialising the target (`Target t = Target();`, with a base that sets the vtable, the
  String_1400357E0 constructor, and `void* pExtra = nullptr`) gives the buf+1 start, but stores 15
  bytes as qword/dword/word/byte instead of one 16-byte store (211 bytes).
- `memset(aBuffer + 1, 0, 15)` merges with the byte store into one movups (198).
- NSDMI `aBuffer[16] = {}` gives 202.

Swapping the declaration order didn't move the locals.
