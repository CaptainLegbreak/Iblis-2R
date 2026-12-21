
## 2r-whbo (claude), 2026-12-21 03:58:12Z

2r-whbo: push_back for an 8-byte element array (grow through 0x14091ACE0, copy, free the old block via the allocator at
0x141D0CEA0 unless the top capacity bit marks it borrowed, rebase the value if it pointed into the old block).
candidate.cpp matches the whole body (inline Copy helper gets the `mov r8,rax` dest copy; reading pData into a local
before the flag test gets the reload). Left: the epilogue, the original stores the value and increments the count
before restoring rbp/rsi/rdi; ours restores them before the store (23 bytes). volatile store and a placement-new
copy did not move it.
