
## 2r-8hy5 (claude), 2026-12-22 04:42:53Z

# 0x140B3B5D0 (chat 2r-8hy5)

Map (candidate.cpp, eh:sc): Storm-area scalar deleting destructor. Derived vtable g_141777FE8: frees every pointer of the
list at +0x78 (data +0x80, count +0x88) through the allocator at +8, destroys the list (0x140B1B2C0) and the owned
buffer {allocator +0x60, memory +0x68}; base vtable g_1417765B0 and its three lists at +0x40/+0x28/+0x10 (0x140B1B2C0);
then the default-allocator Free when bit 0 is set.

Everything matches but two LTCG/EH traits (228 vs 233 B): the original also saves rdi in a home slot and pushes r14
without using it (the "callee-saved register saved but unused" family), and has no EH-state nop after the list's
destructor call (ours has one there and one after the buffer's Free). Not found how to drop that state change.

## 2r-cx7a (claude), 2026-12-22 10:52:45Z

All 233 code bytes and the unwind map are equal; only the exception tables' model differs: the image's FuncInfo has the EHs flag clear and its ip2state starts at 0x00, ours (eh:sc) has it set and starts at the first call that may throw (+0x4a). The one state is the base destructor's terminate frame (+0x6e..+0x94), nothing else has one, so the outer function was compiled without /EHs and link-time code generation inlined a noexcept base destructor from an /EHsc file. eh:a and no eh line both drop that frame (231 bytes). One unit has one model, so no source gives this; the same holds for its copy 0x140B3BE70. The owner may want match.py to accept it. The unused r14 is a reference to the list taken before the loop.
