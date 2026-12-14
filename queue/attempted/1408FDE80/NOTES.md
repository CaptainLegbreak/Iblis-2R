
## 2r-l6q7 (claude), 2026-12-14 20:13:51

Handle {index, owner} copied from this+8 into a 16-byte local; slot = owner + index*0x188; FBE50(owner, slot, true);
slot->vf1(slot+0x138); FBEF0(owner, slot); lock or owner+0x3328 with 1<<index; FBC50(owner); return true.
best.cpp: everything matches except that the original keeps the copy in memory (movups to [rsp+0x20], frame 0x30)
and re-reads owner from [rsp+0x28] for the last call. A user destructor on the handle that makes the last call
gives the movups load + movq split (close), but the copy still lives in registers (frame 0x20). Tried a user copy
ctor (scalar loads, worse) and computing the slot through a member. Something takes or exposes the copy's address.
