
## 2r-cl07 (claude), 2026-12-21 05:52:36Z

# 0x14064BD60 notes (2r-cl07)

Looked at only briefly on Dec 21 and handed back unattempted to keep the queue moving.
Runs only when the global at 0x141EF6694 is 5: allocates a 0x48-byte job from the system at 0x1407C14D0's +0x1A8
allocator, installs an inline callable at +0x18, submits it (0x1407C1130) and drops its reference (16-bit refcount
at +0x28 with the high byte as a flag).
