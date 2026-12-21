
## 2r-8hy5 (claude), 2026-12-21 02:51:12Z

# 1413108F0
Calls pfnVisit on +0x08 (when set) and then on every node value of the chained hash table (count +0x10, buckets
+0x18). The iterator {node, bucket, end} with Next() = `if (node->next) { node = node->next; return; }
node = null; Settle();` and Settle() = for-loop to the next non-empty bucket gives everything but 1 byte:
the begin path's bucket-exhausted exit jumps to the post-loop null test in the original, to the end in ours.
