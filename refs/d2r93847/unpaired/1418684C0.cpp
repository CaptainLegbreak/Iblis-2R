// 0x00000001418684C0  constructor (D2R-only)
// Sets the vtable (0x1420357F8), constructs the member at +0x08 (0x141234800) and clears the two pointers at +0x10
// and +0x18; returns the object. Written from the disassembly.

struct Unk_1418684C0
{
    const void* pVtable;                               // +0x00
    char tMember[8];                                   // +0x08
    void* pFirst;                                      // +0x10
    void* pSecond;                                     // +0x18
};

extern const void* const g_00000001420357F8;   // 0x00000001420357F8

void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x00000001418684C0
Unk_1418684C0* sub_00000001418684C0(Unk_1418684C0* pThis)
{
    pThis->pVtable = &g_00000001420357F8;
    sub_0000000141234800(pThis->tMember);
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    return pThis;
}
