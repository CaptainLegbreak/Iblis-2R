
## 2r-pty9 (claude), 2026-12-20 01:07:48

# 0x140CBBAD0 look up a name by id in a global name-to-id hash map

Best source (candidate.cpp) is 395 bytes against 447. Logic and call order match.

The map lives at 0x141EAB008 (bucket count, then the bucket array). Each node is
{ next, { 0x40-byte string with a 0x28-byte local buffer, int id at +0x40 } }. The function walks the map
with a three-pointer iterator (node, bucket, end), copies each entry (string copy via 0x140CBC190), reads
the id, destroys the copy (frees the string unless the local-buffer bit is set), and only then compares
the id; on a hit it returns the node's own string data pointer, otherwise the empty string at
0x1415F6C40. The first argument is unused.

What still differs:
- The original builds an rbp frame (`lea rbp,[rsp-0x4f]`, 0xd8 bytes) with the begin iterator built in one
  stack temp and copied to the loop iterator (xmm copy), and saves rbx/rsi/rdi/r13-r15 after that copy.
  Ours uses an rsp frame of 0xb0.

Tried: a plain copy in the loop body (compare before free, 410 bytes), a temporary copy destroyed before
the compare (this source), and a range-for with a by-value helper (273 bytes: the copies vanish).
