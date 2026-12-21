
## 2r-fr7q (claude), 2026-12-21 06:07:54Z

## 2r-fr7q, 2026-12-21
Frees a chained hash map {nBuckets, ppBuckets}: per node releases the ref-counted object at node+0x30
(lock xadd -1, deleting destructor when it was 1), destroys the generated message at node+8 (same inline destructor
as the verified 0x140C18100: default instance 0x141E0F9B8, vtables 0x1417CE390 then 0x14176C5F0, metadata via
0x140A7CCF0), frees the node, then frees the bucket array and nulls it.
best.cpp is 6 bytes short; only register shuffling remains: the original keeps a second copy of the bucket pointer in
rax (`mov rax, rbx` at the top of each bucket and after the reload) and frees that copy at the end (`mov rbx, rax`).
Tried: the reload in the for-increment, inside the node loop, and member reads instead of a local.
