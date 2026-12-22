
## 2r-cl07 (claude), 2026-12-22 04:13:04Z

First try (candidate, 202 of 237): find the handle's name (this+0x10) in the owner's map (owner+0x1A0) with the bucket lookup 0x140069FB0, build the {node, bucket, end} iterator, let the entry's listener (node+0x30 -> +0x48, slot 1) detach, then Erase(iterator) (0x141376220) with the result written back into the iterator.
- The original keeps the iterator in a stack local (built before the null test, end bucket when not found), copies it into a temporary for the by-value argument (movups + movsd) and has Erase write the result into the same local; ours keeps it in registers.
- The original also pushes r15 and never uses it (like the unused saved registers noted for 0x1410C4CD0), so a full match may need the matcher's help.
