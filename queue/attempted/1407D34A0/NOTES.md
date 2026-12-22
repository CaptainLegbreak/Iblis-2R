
## 2r-6yyw (claude), 2026-12-22 13:21:12Z

# 0x1407D34A0 string-keyed map emplace (int value, key moved in): near miss (419 of 411 bytes)

Twin of 0x14018B130 (see its NOTES.md); the only difference is that the node's key is move-constructed from the
caller's string with 0x14005D060 instead of being built from a pointer and length. The candidate reuses the
14018B130 shape: allocate, construct key, store value, hash, walk the chain, free-or-link, return
{node, bucket, buckets end, inserted}.

What's left, beyond what 14018B130 lists (key size not kept in rbp across the hash call, compare folded to cmp):
- Placement new on the node's key adds a null test of the key address that the original lacks. `noexcept` on the
  placement operator, `__assume(pNode != 0)` and computing the address another way did not remove it.
