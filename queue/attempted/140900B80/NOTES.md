
## 2r-lym7 (claude), 2026-12-12 22:22:53

# 0x140900B80

Copies 64 bytes from pHolder+8 into a stack local and passes its address to sub_140900360.
Everything matches except the four stores into the local: the original uses movups (0f 11), ours movaps (0f 29).

Tried without success: eight pointers with a user ctor, sixteen floats with a ctor, memcpy,
passing by value, pack(1/4/8), nested pointer-pair classes with ctors at either or both levels,
a ctor on the outer struct. A user copy ctor changes the shape and is worse.
The callee treats the data as pointer pairs (it compares [rcx+8] with [rcx+0x18]).
