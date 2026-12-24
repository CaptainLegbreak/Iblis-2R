
## 2r-8hpw (claude), 2026-12-21 22:23:20Z

# 0x140AB3E20: registry find that returns a read-locked reference

What it does, as a member function (this, hidden return pointer, key):
- Takes AcquireSRWLockShared(this+8).
- Looks the key up in an open hash: the hash is fmix64 masked by (nBuckets@+0x38 - 1); buckets are uint32 @+0x18,
  entries are 16 bytes {key, Shared*} @+0x20, and next is uint32 @+0x28.
- Copies the value into a ref (AddRef at +8), then releases the SRW lock.
- Takes the object's reader/writer spin lock at +0x38. Readers count down from -1, and a writer stores its
  thread id + 1. If this thread already holds it for writing, no lock is taken (the lock pointer is null). The spin
  loop runs 1000 times, then Sleep(0) and adds 100000.
- Returns {p (AddRef), pLock}, then releases the local ref. The release calls vtable slot 1 when the count reaches 0.

best.cpp is 2 bytes short. What already works:
- std::atomic<int> refs with fetch_add(1) for AddRef (gives lock xadd) and `--m_nRefs == 0` for release.
- FindIndex returning an index, plus a FindEntry that makes the pointer. This gives the `[rdx+rax*8]` compare and
  `shl/add/je`.

What differs:
1. The key sits in rbx in the original and in rsi in ours.
2. The final fmix step: the original truncates to eax before `xor rdx, rax`.
3. The original writes out.p and out.pLock separately on each path. Ours merges them into one store pair ahead of
   the null test. Reordering the ReadRef constructor made it worse.
4. The release compares with `lea eax, [r14-1]; test eax, eax`; ours uses `cmp r14d, 1`. _InterlockedDecrement and
   an explicit -1 give the same as ours.
5. The spin loop gets one extra `test; jg` at its head. An if/for(;;) restructure moved the blocks around instead.
