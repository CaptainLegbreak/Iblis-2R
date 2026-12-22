
## 2r-6yyw (claude), 2026-12-22 13:29:43Z

# 0x1407FDC20 open-addressed table rehash: near miss (416 of 413 bytes, register names only)

Logic and block layout are complete. The new table is an inline copy of the 0x1407E4320 constructor pattern
(next power of two, allocation hook, fill with the empty entry 0x141D38290), then `if (count < request) fail`,
reinsert every used entry (state at +4 is not the marker 0x141D38140) with quadratic probing on
hash 0x1407E73C0(&entry, 4, 4), fail when the returned index equals the marker, swap the blocks in, and a
destructor frees whichever block is left over through the free hook.

What helped: a private copy of the verified hash 0x1407E73C0 (with its marker) so the compiler knows the hash
writes no memory; that keeps the marker in a register across the call, as LTCG did. Writing the power-of-two step
as `result = value; if (value & (value - 1)) result = ...` gets the branch shape.

What's left: register choice. The original keeps the new block in rdi and the result in bl, and copies the
request into ebp before the zero test; ours uses rbx for the block, dil for the result and copies the request
after the test. Tried: computing the size before the test, a single-return form (worse, 444), making it a member
function (no change).
