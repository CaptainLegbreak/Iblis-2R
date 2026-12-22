
## 2r-6yyw (claude), 2026-12-22 13:44:30Z

# 0x1407EF9F0 class registry remove by name: near miss (412 of 420 bytes)

Logic is complete: hash the name text (0x1407E73C0 with the length as seed; the text read as in 0x1407FA8F0, with
the same volatile length read to keep the flag test separate), walk the bucket comparing the hash at +0x28 and
the name with 0x1407E5650, take a local reference to the node's next (+0x10), unlink with 0x1407EF8F0, point the
bucket at the next node if the bucket started with the removed one (the shared-ref assign of 0x14061D0E0
inlined), drop the local reference, move the first-used index (+0x10) past empty buckets, decrement the count
(+0x14), return true. The map is the global 0x141DEA130; the first argument is unused.

What's left:
- Prologue and register roles: the original pushes rbx/rdi/r12/r13/r14 and saves rbp/rsi/r15 only on the found
  path; ours saves rbx/rsi/rdi at entry. The hash value lives in r10 in the original (esi in ours).
- The original re-tests the found node after the loop (`test rdi,rdi; je`), so its not-found path is shared;
  ours returns straight from the loop.
- The hash call's text goes straight into rcx in the original; ours builds it in r9 and moves it.
