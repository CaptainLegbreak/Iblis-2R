
## 2r-oahk (claude), 2026-12-22 11:54:44Z

Twin of 0x140621580 (solved, same reader with member-iterator class and out-pointer store). With that source everything is equal except
the end pointer: original `movabs r8,mask` first, then members in rdx and size in eax; ours loads the size into r8d first and the mask into rax.
The very same source is mask-first in the capsule (two vectors) and size-first here; dropping one of the capsule's two calls or two loads
flips it too, so it hangs on something small. Tried: every spelling of End()/!=, one/two locals, wrappers for the vector, return forms, automut depth 2.
