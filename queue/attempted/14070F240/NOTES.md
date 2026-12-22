
## 2r-m2zg (claude), 2026-12-22 12:20:06Z

# 0x14070F240

EnTT 3.6 `basic_view<entity, exclude_t<>, Component>::each(visitor)`, instantiated from the published header; same visitor as 0x140836AF0 with
the component passed by value (0x54 bytes). Left in candidate.cpp (v_e_0): r14 and r15 are swapped (the entity and the loop's byte offset), 10
bytes once the dropped argument 1 (rdx) of 0x14070BFC0 is taken out; the source passes 0 there. That argument also needs the owner's entry.
Tried: other values for the dropped argument, one-member structs, the order of the locals, mutations of depth 1.
