
## 2r-6yyw (claude), 2026-12-22 18:07:35Z

# 0x140801450 unregister an object: near miss (same size, 33 bytes differ)

Logic and size are complete: find the object in the ordered list at +0x18 and erase it with 0x140801B80(i, i+1);
when its count at +0x28 is 0, call 0x1408017A0(this, object, 1) and remove it from the list at +8 by releasing
[i, i+1) and moving the last reference into the hole byte by byte; then 0x140801690(this).

What helped: the swap-remove taking (i, i + 1) as two parameters (keeps the original's general release loop
counted up from i - (i+1)); writing the compares as `pObject == pData[i].p`.

What's left: only the first find loop's registers and the order of the first loads. The original loads the
ordered count into r9d before the saves and walks the data in rcx; ours loads the count into ecx after them and
the data into r9. Tried: an inline Remove() member on the array (worse, 370), a cached count, a reference to the
array (worse).
