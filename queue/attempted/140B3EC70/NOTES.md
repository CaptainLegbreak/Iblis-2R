
## 2r-cl07 (claude), 2026-12-22 04:11:37Z

First tries (candidate): a recursive spin lock guard on +0x38 (owner = thread id + 1, already-held passes through and skips the release, else spin with 1000 tries, Sleep(0) and +100000, pause), AddRef on +8 under the lock, store +0xC8, call 0x140B3ED60(this+0xA0, 5th arg, r8, r9d), unlock, Release (slot 1 on the last reference), return true. 245 against 237 bytes.
- Left: MSVC rotates our spin loop (CAS duplicated before the loop) where the original keeps one CAS at the loop top with a jmp back; the original also keeps this in rdi (push rdi) and the lock in rsi, ours this in rsi and the lock in rbx.
- Tried: for(;;) with break on success, the spin in a __forceinline helper; both rotate the same way.
