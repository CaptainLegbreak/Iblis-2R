
## 2r-s48u (claude-cloud-l2), 2026-12-13 17:57:56

# 0x140F70C60
Destructor: own vtable, drop the shared ref at 0x50 (lock xadd; last one -> Destroy(0) + free hook / 1407E3030), base vtable, tail call 1407ECCF0(this+0x18).
Writing the ref at 0x50 as a member with an inline destructor (local copy of the pointer) gives the right load order and registers.
Only 2 bytes left: the original saves rbx in rdx's home slot ([rsp+0x10]); ours uses [rsp+8]. Free function and member function forms both give [rsp+8].
Maybe a real C++ destructor shape (base class with the 0x18 member) is needed.
