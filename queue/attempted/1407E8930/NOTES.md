
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:36:20

# 0x1407E8930 (lane 4)

Destructor: sets vtable g_141755E30, releases the shared object at +0x50 (lock xadd on +8; on the last reference
calls its slot-0 destroy with 0, then frees through the free hook g_141DE7278 or 0x1407E3030), sets the base vtable
g_1417560E8 and tail-calls 0x1407ECCF0 on the base part at +0x18. best.cpp has the same body and size (112 bytes).
What differs is the start: the original saves rbx at [rsp+0x10] (not [rsp+8]) and loads [rcx+0x50] after the
vtable store, so a second home slot is taken by something we don't model. Tried: an unused second parameter, an
if-with-initializer, a local copy of this, a member smart pointer with an inline destructor. None moved the save.
