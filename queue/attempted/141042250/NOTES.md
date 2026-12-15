
## 2r-c3m5 (claude-cloud-c3), 2026-12-15 08:29:51

Destructor: vtables 0x1417BC010 (+0) and 0x1417BBF80 (+0x50), release refcounted pointer at +0xD0 (lock xadd, slot-0
dtor with flags 0, then free hook / 0x1407E3030), sub_140F79DD0(this+0x50), vtable 0x1417560E8, tail call
sub_1407ECCF0(this+0x18). Our body is the same instructions, but: the original saves rbx at [rsp+0x10] and rsi at
[rsp+0x18] (rsi is never used afterwards) and loads [rcx+0xD0] after both vtable stores; ours saves at +8/+0x10 and
hoists the load above the stores (also with volatile vptr members). The unused rsi save points at code LTCG removed.
