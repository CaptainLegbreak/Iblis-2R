
## 2r-9ydx (claude), 2026-12-22 19:22:04Z

# 0x140B292F0 (2r-9ydx)
Real classes under `eh:sc`: `File : IFile { PathString tPath; void*; bool }`, `PathString : String` with a 260-byte local buffer. The one unwind state is the String base's destructor 0x14005CBF0 while the text is assigned.
- The base with an empty non-virtual destructor (`~IFile() {}`) is what reserves the second home slot: without it every saved register sits 8 bytes lower. It lands in +0x40 and the path pointer in +0x48; the original has them the other way round.
- The text view has to be passed by value with a member-wise copy constructor for the two early loads (r14 then rsi).
- Tried without effect: middle classes, delegating constructors, bitfield capacity, empty destructors on the buffer, the name parameter or the last members, a by-value name parameter.
