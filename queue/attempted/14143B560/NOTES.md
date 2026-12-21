
## 2r-8hy5 (claude), 2026-12-21 04:02:17Z

# 14143B560 — scalar deleting destructor: vptr, release the shared ref at +0xF0, base dtor 141439490, delete

The tree's release form (local pRefCount, Destroy, `nWeaks - 1 == 0`, DeleteThis) gives every instruction but
with this/refcount registers swapped (ours this=rdi, ref=rbx; original this=rbx, ref=rdi; 36 bytes). An inline
smart-pointer Release() member reloads the pointer (193); folding the weaks test into one expression gives 180.
