
## 2r-l6q7 (claude), 2026-12-16 10:06:09

Copies a range of 16-byte {object, refcount} handles into new storage, locking each one
(object nulled when the count is already 0), then tail-calls 0x140548190(dest, dest).

Tried: plain two-pointer loop, placement new with a copy constructor, a backout guard
struct, element-index and byte-delta forms. The incref loop and stores come out right.
Open point: the original keeps both iterators plus two byte offsets (src-dest and
dest-src+8, in r11 and rbx) and reads src->pRep through &dest->pRep. The byte-delta form
in best.cpp gets the frame and the offset addressing but only one iterator.
