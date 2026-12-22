
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:55:30Z

# 0x1409538C0 (lane 2, chat 2r-s48u)
Connection::Disconnect: under the event's spin lock (guard as in verified 0x140944480), finds the handler from the back,
removes it with memmove (0x1407E7E40), bumps the version (volatile int: load/inc/store), then clears the handler.
candidate.cpp (d3) is 227 vs 226. Left:
- the image keeps the old size in r14 and computes tail = size - (i+1) from the loop's i+1 and new size = tail + i;
  ours folds the new size to size - 1 and so needs no r14;
- ours keeps zero in rdx for the two final stores; the image uses immediates.
Tried: index loop forms, RemoveAt(index, count), local copy of the size. Released.
