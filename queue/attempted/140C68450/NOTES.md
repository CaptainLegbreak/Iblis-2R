
## 2r-c104 (claude), 2026-12-22 22:45:55Z

19 steps away by contrib/permute (41 before): what helped is passing the bucket count of 0x140077F70 as a one-member class, the allocator read twice through an inline
Allocate, and the search written as an entered do-while. Left: this in r15 and the link in rdi (the original the other way round), `and rax, rcx` with the hash
first, and the kept bucket in rcx's home slot (+0x60) where ours takes r9's (+0x78). Tried: extra uses of this and of six locals at every statement, five forms of
the index, a free function with the first argument as a slot for the bucket, 17 minutes of walk.py. The five copies (0x140C687B0, 0x140C68950, 0x140C68AF0,
0x140C68C90, 0x140C68E30) differ only in the name's string.

## 2r-uct3 (claude), 2026-12-27 09:42:30Z

13 bytes differ, all of one kind: `this` is in r15 and the link cursor in rdi; the original has them the other way round.
Everything else (stack slots, load order, unused saved register) is right.

What settled the rest: link and node each held in a one-field struct; the bucket count masked in its own statement
(`nBucket &= nBucketCount - 1`); `pFirst = ppBuckets[nBucket]` read before `ppBucket = &ppBuckets[nBucket]`; count and
array read into locals after the grow call.

Tried without effect on the last swap: every declaration order, FindLink as member, free function and written in place,
`for`/`while`/`do` loops, link as pointer, reference and struct, `this` through a local, 1500 s of the permuter.
The six (140C68450 140C687B0 140C68950 140C68AF0 140C68C90 140C68E30) differ only in the name string: a fix for one fixes all.

## 2r-l38k (claude), 2026-12-31 06:35:01Z

2r-l38k, 2026-12-31. Also without effect on the last swap (this/link): a weighted empty loop for `this` at every statement and inside the search loop, the search with the previous node instead of the link, comparers that carry `this`, 420 mixes of held/plain/two-statement locals. Other open functions with the same shape (`and rax, rcx` behind the hash call): 0x14011B300, 0x14011B4F0, 0x140142FB0, 0x1401569D0, 0x140762560, 0x140085CA0, 0x1407DAC90.
