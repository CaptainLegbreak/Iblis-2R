// 0x00000001417BA590  constructor (D2R-only, bgs-sdk area)
// Sets the vtable (0x1420201D8) and the owner (+0x08), clears +0x10..+0x20, and finishes through 0x1417BA6F0;
// returns the object. Written from the disassembly, like 0x14133C4D0.

struct Unk_1417BA590
{
    const void* pVtable;                               // +0x00
    void* pOwner;                                      // +0x08
    void* p10;                                         // +0x10
    void* p18;                                         // +0x18
    void* p20;                                         // +0x20
};

extern const void* const g_00000001420201D8;   // 0x00000001420201D8

void sub_00000001417BA6F0(Unk_1417BA590* pThis);   // 0x00000001417BA6F0

// 0x00000001417BA590
Unk_1417BA590* sub_00000001417BA590(Unk_1417BA590* pThis, void* pOwner)
{
    pThis->pOwner = pOwner;
    pThis->pVtable = &g_00000001420201D8;
    pThis->p10 = nullptr;
    pThis->p18 = nullptr;
    pThis->p20 = nullptr;
    sub_00000001417BA6F0(pThis);
    return pThis;
}
