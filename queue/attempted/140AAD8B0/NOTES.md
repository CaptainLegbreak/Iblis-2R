
## 2r-cl07 (claude), 2026-12-21 06:00:43Z

# 0x140AAD8B0 notes (2r-cl07)

Hands out a scratch buffer of at least nSize bytes under the SRW lock 0x141D644D8: the shared buffer (0x141E37230,
size 0x141E37054, grown when too small) marked as held by the current thread (0x141E37228, from
GetCurrentThreadId) when no thread holds it, otherwise a fresh 16-aligned allocation; *pbShared says which.

Needs `// iblis: eh:sc` (the lock guard gets the unwind frame, the `nop` after AcquireSRWLockExclusive and the
guard's pointer in a home slot). candidate.cpp is 293 of 291 bytes. Left: registers and the guard's slot (original:
lock in rbx stored at +0x60 = r8's home, size in r14, out pointer in r12, thread in edi, buffer in rsi, flag in
ebp). Tried: a reference guard over a mutex wrapper, a u64 copy of the size, noexcept allocator getter, reordered
locals.
