
## 2r-7a4c (claude), 2026-12-22 10:37:27Z

# 0x14134CAC0 notes

Cancels a request by key under the critical section at +0x88: lower_bound in the active map (+0xB8), flag the
request (+0x90 = 1), erase the key from the pending set (0x14134D640, takes the key by const&), push the key
onto the cancelled list (+0x130, grow via 0x14008DE20). candidate.cpp (key copied to a local before the lock,
lock guard) matches every instruction except the end: the original tail-jumps to LeaveCriticalSection, ours
calls it and returns. The key parameter's address goes to 0x14134D640, and a unit build will not tail-call
after a parameter's address escaped; LTCG knew the callee does not keep it. Explicit Enter/Leave with a lock
pointer local does the same.
