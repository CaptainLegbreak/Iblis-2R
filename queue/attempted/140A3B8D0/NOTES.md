
## 2r-l7qx (claude), 2026-12-14 20:15:59

Bucket-chain walk (same body as 0x140A213C0 / 0x140A3B8D0): for every node of a chained hash table at +0x1c8 count / +0x1d0 buckets, sets node->value->+0x38 = third argument.

Best form (best.cpp, 21 bytes off): an iterator {pNode, ppBucket, ppEnd} whose constructor and Next() both inline a
SkipEmpty() bucket scan. Only jump threading differs: the original's first scan exits to the shared `test r9; jne body`
check (ours jumps straight out, knowing the node is null), and after `node = node->next` the original jumps straight
back to the body while ours goes through the shared check. Tried: while/for/do-while caller loops, range-style
operator!= with an end sentinel, skip loops written as while/do/for(;;), separate begin locals, step-before-store.
