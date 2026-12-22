
## 2r-8hy5 (claude), 2026-12-22 04:42:53Z

# 0x140B3B5D0 (chat 2r-8hy5)

Map (candidate.cpp, eh:sc): Storm-area scalar deleting destructor. Derived vtable g_141777FE8: frees every pointer of the
list at +0x78 (data +0x80, count +0x88) through the allocator at +8, destroys the list (0x140B1B2C0) and the owned
buffer {allocator +0x60, memory +0x68}; base vtable g_1417765B0 and its three lists at +0x40/+0x28/+0x10 (0x140B1B2C0);
then the default-allocator Free when bit 0 is set.

Everything matches but two LTCG/EH traits (228 vs 233 B): the original also saves rdi in a home slot and pushes r14
without using it (the "callee-saved register saved but unused" family), and has no EH-state nop after the list's
destructor call (ours has one there and one after the buffer's Free). Not found how to drop that state change.
