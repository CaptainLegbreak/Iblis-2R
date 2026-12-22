
## 2r-m14k (claude), 2026-12-22 09:58:36Z

Everything matches except the prologue: the image pushes rbx, rbp, rsi, rdi, r14; ours saves the first four in home slots, and with that
rbp and r14 (third and fourth parameter) are swapped.

- With a plain `char aBuffer[16]` in the key's string the pushes and the registers come out right, but the function gets a stack cookie the
  image lacks (three instructions at each end are then the only difference). A union of the buffer with a pointer drops the cookie and brings the home slots back.
- The lock guard must hold a reference (`ILock& lock`), a pointer member swaps rbx and rdi.
- The key is a temporary in the condition: `if (pHook && pHook->Handle(&Address(nPeer), pData, nSize)) return true;`.
- Tried without effect: safebuffers on the function or on an inline helper, id types, arguments forwarded by reference.
