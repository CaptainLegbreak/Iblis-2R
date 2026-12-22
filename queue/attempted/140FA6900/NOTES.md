
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 00:16:04Z

# 0x140FA6900 (lane 4, 2r-l4k9)

With the verified fabs helper 0x1400C7050 in the unit (anonymous namespace, noinline), pControl now stays in rcx
across the call and the function is the right size (74 B). Left: 11 bytes of scheduling. The original stores the
result to +0x1CC before loading pTarget from +0x238; ours loads pTarget first. Tried a direct assignment from the call,
re-reading the stored value, and an if-declaration for pTarget.
