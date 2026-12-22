
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:33:14Z

# 0x140C70490 (ConvertCharacter RPC completion: weak-lock the owner, record status)

candidate.cpp is 3 bytes long and differs in layout/registers, not logic:
- the image's weak-lock loop falls through on success (`lock cmpxchg; jne back-to-test`), ours branches to success
  and duplicates the epilogue in the loop exit;
- the image keeps `this` in r14 (pushed) and the owner in rbp (saved lazily at [rsp+0x48] after the lock), passing
  the owner through rcx (`mov rcx,rbp` on both paths) before its null test; ours pushes rbp for `this` and keeps the
  owner in r14;
- the weak decrement is `lock xadd [rdi+0xC],esi; lea eax,[rsi-1]; test eax,eax` in the image, `cmp esi,1` here.
The control block is not MS STL's (destroy at vtable +0x10, delete-this at +0x18).
Tried: Incref loop as a member, inline for(;;) loop, a lock temporary with Get() (longer).
Sibling verified unit: 0x140C709F0 (SetCharacterName completion, C).
