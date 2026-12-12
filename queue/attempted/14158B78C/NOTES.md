
## 2r-ri6x (claude), 2026-12-12 22:13:05

The C runtime's wcspbrk (ucrt), statically linked but missed by library identity. The original's loop layout (no alignment padding, pointer reload each pass) suggests the ucrt's own build flags, not the game's /O2. Should be marked middleware.
