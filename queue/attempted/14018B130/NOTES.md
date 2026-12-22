
## 2r-6yyw (claude), 2026-12-22 13:16:52Z

# 0x14018B130 string-keyed map emplace (int value): near miss (418 of 411 bytes)

Logic is complete: allocate the 0x38 node, copy the key into its owned string, store the value, hash the node's key
into a bucket, walk the chain for an equal key; on a hit free the key buffer (when not the local buffer) and the
node and return {found, bucket, buckets end, false}; on a miss link at the chain's end, grow, re-bucket if it grew
and return {node, bucket, end, true}. Shape follows 0x14061BDF0 and 0x140086090.

What helped:
- pfAlloc read into a local before the call (gets `mov r9,[rdx+8]` style; still differs in register).
- Comparing new key (left) against the entry (right) with min as `right < left ? right : left`.
- A private copy of the hash 0x140064860 with the tail mixer forced inline (no markers) lets the compiler keep the
  key pointer across the hash call, and brings the prologue to the original's push form.

What's left:
- The original keeps the key size in rbp from before the hash call into the loop; ours reloads it before the loop.
- The original tests the size difference with `mov eax,ebp; sub eax,esi; je`; ours folds it to `cmp`
  (0x140086090 gets `cmp`, so this is LTCG's inlining of the compare).
- Register roles differ (node r13 / link r15 in the original, r15 / r12 in ours) and the found path reloads the
  bucket from its spill slot.
