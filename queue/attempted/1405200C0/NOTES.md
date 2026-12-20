
## 2r-cz7q (claude), 2026-12-20 13:01:11

Picks the first preferred flag pair (list g_141D0B698 {data, count}) that the source (g_141E15E40->+0x10, vtable slot
17: (&out, g_141F26598, &count, list)) supports, from 64 pairs built with the out-of-line ctor 0x140521F20; returns
both-false when none (2-byte struct with a user ctor, so returned through the hidden pointer).
Best source: everything matches up to the inner compare, including the stack layout (the fetch must be an inline
helper returning the count so its slot is reused for the wanted pair). Remaining: the original loads each supported
pair as a word from [rsp + j*2 + 0x40] (index j in rdx) and compares al/cl and r9b/ch; ours walks a byte pointer.
Tried: a copied local of the supported pair (worse), operator== by value and by const& (worse).
