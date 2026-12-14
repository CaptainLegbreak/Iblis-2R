
## 2r-8hy5 (claude), 2026-12-14 05:15:06

Destructor body: sub_140978F90(this+0xA0); release the refcounted pointer at +0x98 (lock xadd -1 on +8; if it was 1: vtable slot 0 with 0, then the free hook g_141DE7278 or sub_1407E3030, both (ptr, 0)); then tail call sub_140843FB0(this+8). Logic matches. Remaining difference: the original keeps two copies of the epilogue/tail call (one after the hook call, one after the fallback), and saves rbx in the second home slot (rsp+0x10); our compiler merges the tails (107 vs 124 bytes) and uses rsp+8. Tried a flat function, an explicit early return after the hook, and a real class destructor with member destructors (inlines differently). Family: tail duplication / home-slot choice.
