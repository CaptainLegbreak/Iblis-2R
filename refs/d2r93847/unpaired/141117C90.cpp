// 0x0000000141117C90  constructor (D2R-only)
// Sets the vtable (0x141E66CD8), clears the pointer at +0xD0, points +0x28 at the inline storage at +0x30, and
// finishes through 0x141118030; returns the object. Written from the disassembly, like 0x14133C4D0.

struct Unk_141117C90
{
    const void* pVtable;                               // +0x00
    char _unk0x08[0x20];
    void* pStorage;                                    // +0x28
    char aStorage[0xA0];                               // +0x30
    void* pD0;                                         // +0xD0
};

extern const void* const g_0000000141E66CD8;   // 0x0000000141E66CD8

void sub_0000000141118030(Unk_141117C90* pThis);   // 0x0000000141118030

// 0x0000000141117C90
Unk_141117C90* sub_0000000141117C90(Unk_141117C90* pThis)
{
    pThis->pD0 = nullptr;
    pThis->pVtable = &g_0000000141E66CD8;
    pThis->pStorage = pThis->aStorage;
    sub_0000000141118030(pThis);
    return pThis;
}
