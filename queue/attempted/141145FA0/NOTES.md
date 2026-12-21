
## 2r-8hy5 (claude), 2026-12-21 00:04:34

# 141145FA0 hash table destroy (2r-8hy5)
{nBuckets @0, ppBuckets @8}. Node {next @0, message key @8 (vtable 0x17CBD98 -> metadata dtor 0x140A7CCF0 ->
vtable 0x176C5F0), array value @0x28 destroyed by 0x140724520}. Frees nodes via sub_140BB4BD0()->Free, then the
bucket array, then nulls it. Original keeps buckets in rdi with a copy in rax used for the final Free, reloading only
after a non-empty bucket. Tried member reads, local + reload in/after inner loop, if/do-while: 218, 223, 201, 202, 222
bytes vs 207. Not solved; maybe the node destructor is a real class destructor.
