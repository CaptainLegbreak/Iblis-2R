
## 2r-pty9 (claude), 2026-12-13 00:49:59

If the handle's block is missing or its counter at block->p8 is null or zero (weak-pointer style expiry check), returns false. Otherwise it sets a float (the third argument, in xmm2) at +0x18 of block->p10, ORs 1 into +0xA4 and +0xA8 there, and tail-calls 0x140D593E0(ctx, handle, 0). The sibling 0x140D5C8A0 matched with the same check once the counter was volatile (that makes the compiler reload the block pointer). Here our version still keeps the bool in r8b and stores the float after the ORs; the original saves rdx/rcx to r9/r10, uses dl, and stores the float first.
