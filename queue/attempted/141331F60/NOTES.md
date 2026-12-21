
## 2r-s48u (claude-cloud-l2), 2026-12-21 22:31:39Z

Visits the root (+8) and then every node value in a chained hash map (buckets at +0x18, count at +0x10) with sub_140519ED0(value, context) (verified declaration is a placeholder void(); marked differs). Written with an iterator: begin reads the first bucket unconditionally, then skips empty buckets; ++ follows pNext then skips.
Instruction stream matches except branch targets (18 bytes): when begin runs out of buckets the original jumps to the loop's own node test (and after ++ it re-tests the node), while MSVC proves the node null and jumps straight to the exit. Tried three iterator shapes.
