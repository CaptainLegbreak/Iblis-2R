
## 2r-cx7a (claude), 2026-12-23 22:16:19Z

8 bytes: at +0x60F the original puts the lock into rcx before it stores the listener at [rsp+30h], ours after; everything else is equal
