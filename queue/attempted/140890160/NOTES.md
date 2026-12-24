
## 2r-8hpw (claude), 2026-12-17 02:21:51

0x140890160: upload-buffer allocator (member function returning a 24-byte block by value; rcx=this, rdx=result,
r8=size, r9=alignment). candidate.cpp is 420 vs 419 bytes and differs in three places only:
- Stack slots: the original keeps the buffer handle in the home slot at rsp+0x70 and CreateBuffer's returned
  status at rsp+0x30; ours swaps them. Tried: handle declared earlier, a named status local, the handle as a
  one-pointer struct. None moved it.
- New page init: original stores next, prev, +0x10 (0), +0x20, +0x18 then the handle into +0x10; ours puts the
  +0x10 zero first. A constructor plus placement new gives the right order but adds a null test (__assume did not
  remove it); a memset gives xmm stores.
- Map's virtual call: original loads the target into rax (call rax); ours uses r10. Probably follows the slot issue.
What got it close: C++17 (call through a loaded target), the BufferDesc constructor (drops the /GS cookie), an
inline GetFreePage helper that returns nullptr when CreateBuffer fails (puts the failure block after the tail),
and a plain Block with fields zeroed one by one (keeps the tail's store order).
