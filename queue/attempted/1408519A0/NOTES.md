
## 2r-cl07 (claude), 2026-12-22 04:46:07Z

Not written: two callees are open (0x1408523E0, the table's lazy init, and 0x140528980, the hash). Shape: a find-or-insert on a global hash map (count/buckets at 0x141D0B618..): builds the key string with 0x140111C30, hashes it, finds the bucket node with 0x140539BB0; when missing, takes a 0xC8-byte node from the pool 0x140BBD990 under the SRW lock at 0x141D0B5E8, links it at the bucket head, move-constructs the key with 0x1402A5050, zeroes the value at +0xC0, bumps the count, calls 0x140852360 (rehash check); returns &node->value (+0xC0).
