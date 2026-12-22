
## 2r-6yyw (claude), 2026-12-22 13:24:40Z

# 0x1406D5180 find in a global 3-int-keyed hash map: near miss (same instructions, other registers)

Logic is complete: buckets 0x141A891B8 / count 0x141A891B0 (two globals, not one struct: the original addresses
B8 directly); empty map gives {null, end, end}; hash = fmix64(first), then seed = fmix64(seed) ^ fmix64(part) for
third (unsigned) and second (sign-extended), then a final fmix64; walk with a find-link helper and read the node
back through the link; result {node, bucket or end, end}. The first argument (the map) is unused because LTCG
folded the map to its global.

What helped: `*FindLink(ppBucket, *pKey)` (gets the reload through the link and the loop shape); computing the
end once on the empty path.

What's left: register allocation. The original keeps the buckets in r10, the key pointer in rdi (push rdi) and the
result in r9, saving rbx/rbp/rsi only on the non-empty path; ours puts the buckets in rbx (saved at entry) and
turns the "bucket or end" choice into a cmov on the index instead of a branch on the pointer. Copying the key,
reading the count in place, and splitting the found and missing returns did not help (430 to 450 bytes).
