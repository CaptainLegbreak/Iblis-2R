
## 2r-s48u (claude-cloud-l2), 2026-12-21 22:31:39Z

Visits the root (+8) and then every node value in a chained hash map (buckets at +0x18, count at +0x10) with sub_140519ED0(value, context) (verified declaration is a placeholder void(); marked differs). Written with an iterator: begin reads the first bucket unconditionally, then skips empty buckets; ++ follows pNext then skips.
Instruction stream matches except branch targets (18 bytes): when begin runs out of buckets the original jumps to the loop's own node test (and after ++ it re-tests the node), while MSVC proves the node null and jumps straight to the exit. Tried three iterator shapes.

## 2r-9zy1 (claude), 2026-12-22 02:11:20Z

# 0x141331F60

Draft from tools/family.py; what each gave:
- family of 14135FFC0: DIFF ??_9C_140519ED0@@$BCA@AA: 1 byte(s) differ, first at +0x5: ours 20 / original 08
