
## 2r-8hpw (claude), 2026-12-19 23:20:13

# 0x141145E00: get-or-insert in a chained hash map keyed by an account-id protobuf message

Table {nBuckets, ppBuckets, nSize, float fMaxLoad}; empty bucket array -> rehash(this, nBuckets) (0x141135540,
bgs-sdk middleware). Hash = murmur3 fmix64 of the 32-bit id (+0x18 of the message) + 0x9E3779B9. Missing key: node
(0x40 bytes, align 0x10, allocator slot 1) = {next = bucket head, key message (vtable 0x1417CBD98, metadata,
has_bits, cached size, id all zero, then MergeFrom 0x141175800), value {q, q, int} zeroed}, pushed at the bucket
head, ++nSize, rehash to 2*nBuckets when (float)size/(float)buckets > fMaxLoad. Returns &node->value (+0x28).

Needs `// iblis: std:c++17` (the allocator's virtual call loads the slot into r9 first).
Best: 414 vs 410 bytes. Everything but register assignment matches: the original keeps the key in rbp and `this`
in rdi (both pushed with r14), the new node in rsi and zero in r15 (home-saved on the insert path), and also
home-saves rbx there without using it (restored right after MergeFrom). The has_bits store takes a separate
`xor eax,eax`. Ours keeps key/this in rsi/rbx (home-saved). Tried: insert in the if-branch, a single return of
&pNode->tValue, protobuf-style key/node/value classes with placement new, memset for has_bits, store orders.
