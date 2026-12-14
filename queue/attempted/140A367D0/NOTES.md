
## 2r-8hy5 (claude), 2026-12-14 09:08:30

# 0x140A367D0

Destructor: calls GetUnlocked() when the worker at +0x40 is set (result discarded), releases the worker, CloseHandle on +0x48, releases +0x30, destroys +0x58 via sub_140A370A0, resets to vtable 0x1417320E0. Every instruction matches except where the discarded 0x10-byte GetUnlocked result lives: the original reuses the caller's home slots (rsp+0x30, frame 0x20), ours gets its own stack slot (rsp+0x20, frame 0x30). Same home-slot family as earlier releases. Candidate kept in work/.
