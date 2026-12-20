
## 2r-cz7q (claude), 2026-12-20 13:14:10

Grows a context's array of 32-byte entries (count +0x10, array +0x58, current = array + base(+0x50)*32 at +0xA0)
to used(+0x98) + nMore + base, rounded up to even, through the context's allocator callbacks (+8 alloc(ctx,size),
+0x10 free(ctx,p), +0x18 realloc(ctx,old,new,p)); zeroes the new entries. Returns 0, 6 (negative count), 10
(> 0x3FFFFFF entries) or 0x40 (out of memory); every error path stores the (old or null) array back to +0x58.
Likely a C library (paired exact with 93847 0x141045A00, which has no source). Logic complete in the attempt;
remaining: frame and register shape (original pushes rsi/r14/r15 and saves rbx/rbp/rdi lazily; ours saves four in
the home area), and the original sums used + nMore + base in that order. Two layouts tried (early return vs one
`if` around the whole body, unsigned vs int counts).
