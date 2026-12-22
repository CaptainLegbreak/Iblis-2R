
## 2r-m14k (claude), 2026-12-22 09:50:11Z

best.cpp has the right size and every instruction up to the stream; the first vector's address is in rbx here and rdx in the image,
and the copy loop's schedule follows from that (18 bytes).

- The slot's id must be read inside the search loop's condition (`pSlots[nSlot].nId`), not in a local before it.
- The stream is a small view (data, count, stride) whose constructor starts empty and fills in when `nStride - 1 > 14`; with plain
  locals the stride goes to ebx and the address to r11.
- Tried without effect: the order of the view's members, the index through a Find helper, the stream reference through a method.
