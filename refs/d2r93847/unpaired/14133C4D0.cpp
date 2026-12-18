// 0x000000014133C4D0  constructor (D2R-only)
// Sets the vtable (0x141FB0E08), constructs the member at +0x08 (0x141234800) and clears the two pointers at +0x10
// and +0x18; returns the object. Written from the disassembly.

struct Unk_14133C4D0
{
    const void* pVtable;                               // +0x00
    char tMember[8];                                   // +0x08
    void* pFirst;                                      // +0x10
    void* pSecond;                                     // +0x18
};

extern const void* const g_0000000141FB0E08;   // 0x0000000141FB0E08

void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014133C4D0
Unk_14133C4D0* sub_000000014133C4D0(Unk_14133C4D0* pThis)
{
    pThis->pVtable = &g_0000000141FB0E08;
    sub_0000000141234800(pThis->tMember);
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    return pThis;
}
