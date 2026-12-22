
## 2r-cl07 (claude), 2026-12-22 08:34:24Z

# 0x140B33F10
Takes a {shared object, back pointer} handle by value; if the object is set, removes its key (+0x18) from the set
at this+0x18 (0x140B342A0) under the SRW lock at this+8; the handle's destructor clears *back and drops the
reference (lock xadd, vtable slot 1).
Not solved: the original keeps two separate inlined destructor copies (the null path ends in its own epilogue and
tail-calls slot 1, the other path calls it), and it fills the key slot after `lea rdx,[rsp+0x38]`. Our builds merge
the two destructors into one tail (155 bytes vs 198) and store the key before the lea. Tried: early return, a local
for the object after the back-pointer store, __forceinline destructor, key as u64 local, const u64&, struct temporary,
key with a destructor, key with a user copy constructor passed by value.
Likely next tries: the handle moved into a local (two objects, two destructor calls), or a different handle type
(e.g. a weak/observer pair) whose destructor is out of line in the tree.
