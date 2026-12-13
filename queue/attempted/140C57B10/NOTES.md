
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:39:58

# Notes (2r-d6o7)
Hash map lookup of the global key g_000000014199FB28: murmur3 fmix64 of the key, masked by (bucket count at +0x38) - 1, bucket array at +0x40, nodes {next, key, value}; the loop has no null check (key always present).
Two differences remain: the original loads the bucket count right after the first multiply (before the second shift/xor), and its search loop is not rotated (`cmp; je out; mov rax,[rax]; jmp back`), where ours is rotated with a duplicated compare. Unrotated small loops look like PGO (loop body treated as cold).
Tried: while loop, for(;;) with return inside, mask in a local before the mix, key on either side of the compare.
