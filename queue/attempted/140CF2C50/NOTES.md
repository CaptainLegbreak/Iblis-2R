
## 2r-cl07 (claude), 2026-12-21 03:58:39Z

0x140CF2C50: deletes every owned pointer of a deque (8 per block: map +0, map size +8, offset +0x10, size +0x18; deleting
dtor slot 0 with 1), frees every block and then the map (tail call). The loop body matches except that the original keeps
the element offset in a second register (`mov rdx, rbx` before the loop and after each increment, then shifts/masks rdx in
place); plain index loops, a copied offset and an iterator struct all fold the copy away here.
