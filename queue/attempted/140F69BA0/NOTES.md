
## 2r-pty9 (claude), 2026-12-19 22:06:08

# Settings merge with a list of shared entries: sibling of 0x140F803B0

candidate.cpp (309 of 315 bytes) has the right flow: swap the two lists when this one is shorter, grow with
0x140816520, copy-construct each 16-byte entry (pointer plus shared object, `lock inc` on its count), assign the
three shared objects at 0x78/0x68/0x70 by flags 4/1/2 with 0x14061D0E0, then tail-call 0x1407EED70.
Two differences remain:
- The list swap uses r8 as the temporary and keeps the source in rdx, where the original moves the source to rbx
  first and uses rdx. 0x140F803B0 has the same difference and its notes list eight forms that did not fix it.
- The copy loop: the original reads the source as [dest + (source - dest)] with one moving pointer. Ours moves
  both pointers. An explicit offset variable, an index loop and `pSource[p - pSlot]` were all longer (324-341).
