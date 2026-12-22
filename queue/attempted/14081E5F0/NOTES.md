
## 2r-c104 (claude), 2026-12-22 04:04:07Z

Finishes a socket connection attempt (sibling of 0x14081DCB0, same class): getsockopt(SO_ERROR); on an error removes and
closes the socket, state 7, listener slot 2; otherwise state 6, getpeername/getsockname into +0x80/+0xA0, listener slot 1;
both then re-lock, swap in a pending listener and release. Unnamed imports: 0x1415DD048 getsockopt, 0x1415DD0E8 getpeername.

The best source has every instruction right; the only difference is their order at +0x8D..+0xA0. Original: `mov eax,7;
mov [rbx+18h],rsi; xchg; mov rax,[g]; lea edi,[rsi+2]`; ours: `mov [rbx+18h],rsi; lea edi,[rsi+2]; mov eax,7; xchg;
mov rax,[g]`. The other branch (state 6) comes out right. All helpers must be __forceinline and the tail shared after the
if/else. Tried: closing and state helpers split and merged, std::atomic members, volatile socket, comma forms, state as
a local or int, _InterlockedIncrement (worse), goto layout, C++17.
