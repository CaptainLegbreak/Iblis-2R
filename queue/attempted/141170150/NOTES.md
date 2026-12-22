
## 2r-cl07 (claude), 2026-12-22 06:27:19Z

# 0x141170150 notes (2r-cl07, Dec 22)

Closes the current connection: it gets the shared connection pointer from 0x141162AA0 (the same shared_ptr shape as 0x1411702B0). With no connection it returns 0x3F4. Otherwise, unless the state (+0x24) is already 3: set the state to 2, call virtual +0x30, and if the socket (+0x10) is valid, set it back to blocking (ioctlsocket FIONBIO with 0) and closesocket it; then set +0x20 = 0 and the state to 3. Returns 0. The shared pointer is released on both paths: the original has two inlined copies of the release, which explicit Release() calls in each branch reproduce.

candidate.cpp is 273 bytes against 273; 9 bytes differ, all home-slot choice. The original keeps rbx at home +0x08 and the ioctl argument at +0x18. Ours puts the argument at +0x08 and rbx at +0x10. Tried declaring the argument at the top and as an array.
