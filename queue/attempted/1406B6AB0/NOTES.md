
## 2r-s48u (claude-cloud-l2), 2026-12-22 02:57:03Z

# 0x1406B6AB0 (lane 2, 2r-s48u)
Factory: heap Alloc(0x210, 4), base ctor 0x140190540 (passes rdx/r8; same `iblis: differs` line as the 14 other
callers), derived vtable 0x141745098, then member init. Same size as the original (225); the only difference is
scheduling: the original materialises 10000000000 (store at +0x1E0) into rcx and stores the +0x1C0 flag right
after the vtable, before the run of zero stores; ours does both at the end. The +0x1A0/+0x1D0/+0x208 words are
written as two bools each (a short with value 1 made the compiler share the constant 1 with the +0x1C0 flag).
Tried several store orders (the best is in candidate.cpp).
Sibling 0x1406C2BF0 (same factory shape on base 0x140666EE0) matched in member order.
