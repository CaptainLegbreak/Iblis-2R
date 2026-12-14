
## 2r-38pl (claude-cloud), 2026-12-14 15:02:03

# 0x140989A40

Lazily points the target's entry pointer (+0x10) at its inline entry (+0x1B0), writes the owner's handle
(this->+8->+0x38->+8) into it twice with kind bytes (+0x10 = 1, +0x28 = 2, +0x38 = 0) and the matching state bytes
(+0x11/+0x29 = state != 2 ? 1 : 3), then tail-calls slot 0x2C8 of the sink at pSource->p0->+8->+0x20 with 2.
Best source is right except for scheduling: the original reads each state byte only after the handle and kind
stores; ours hoists the state compare above them. Tried every statement order, unsigned short bitfields, volatile
state (worse), reading the state through pTarget->entry, and writing through pTarget->pEntry; none keeps the load
after the stores. Likely an alias decision from the original inlining (LTCG).
