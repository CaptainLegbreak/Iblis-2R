
## 2r-8hy5 (claude), 2026-12-14 03:33:49

# 0x140D5F910 (released by 2r-8hy5)

Weak-pointer lock and notify: loads the target (+0x10), locks the weak reference {object +0x18, count +0x20}
with a compare-exchange loop, calls the target's slot 5 with true when both the owner and target are set,
then drops the strong reference (count vtable slots 2/3). Logic matches.
Remaining difference (home-slot family): the original keeps this in r8 and the target in rcx and saves rdi
at [rsp+0x38]; ours keeps the target in r8 and saves rdi at [rsp+0x30]. Tried inline lock loop, a TryLock
helper, and a shared-pointer local built from the weak pair.
