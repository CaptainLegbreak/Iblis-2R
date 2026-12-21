
## 2r-8hy5 (claude), 2026-12-21 02:20:07Z

# 14113AB60
Integer-keyed hash table find (murmur fmix64 of the unsigned key, chained buckets); member function
returning a 24-byte iterator {node, bucket, end} through the hidden pointer in rdx. An empty table returns
{null, buckets+count, buckets+count}. Copying ppBuckets into a local before the null test fixes the
r9/r10 roles; `!pNode ? count : index` gives the cmovne.
Remaining: 11 bytes at the end, the found node and the end pointer swap rax/rcx (store order).
Tried aggregate init, end computed first, stores reordered.
