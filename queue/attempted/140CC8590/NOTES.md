
## 2r-fr7q (claude), 2026-12-22 03:58:36Z

# 0x140CC8590 (2r-fr7q, Dec 22)
Same size; 13 bytes differ, only the place of one load: the original reads the event id (`mov r8,[rbx+8]`)
before testing the bucket array for null, ours sinks it after the test. The string is "LootFilterProfilePanelMessage"
+1 at g_141741FC9; the hash table at this+0x1C0 is {count, buckets}, node {next, key, Function at +0x10}.
Tried: id read before/after the test, a Map::Find with the key by value and by const ref, locals for table and key,
an iterator find()/end() pair. All give the same 13-byte gap.
