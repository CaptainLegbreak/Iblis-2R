
## 2r-8hy5 (claude), 2026-12-22 05:20:52Z

# 14133E5A0 (2r-8hy5)

Copies the service's settings message (service at +0x1E8: slot 14 gets, slot 15 sets) into a stack message
(vtable 141820868, string field, shared ctor helper 1415167D0), MergeFrom 1415180E0, has-bits |= 0x180,
fields +0x68 = arg3 and +0x70 = arg2, hands it back, destroys it (141516840).

candidate.cpp is instruction-for-instruction the same body; only the prolog differs: the original saves
rbp/rsi in home slots (and pushes rdi), ours pushes rbp, rsi and rdi (push vs home-slot family), with
rbp/rsi roles swapped. Tried statement order and a service local.
