// 0x000000014187E750  constructor (D2R-only)
// Sets the vtable (0x14203A048), constructs the member at +0x08 (0x141234800) and clears the two pointers at +0x10
// and +0x18; returns the object. Written from the disassembly.

struct Unk_14187E750
{
    const void* pVtable;                               // +0x00
    char tMember[8];                                   // +0x08
    void* pFirst;                                      // +0x10
    void* pSecond;                                     // +0x18
};

extern const void* const g_000000014203A048;   // 0x000000014203A048

void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014187E750
Unk_14187E750* sub_000000014187E750(Unk_14187E750* pThis)
{
    pThis->pVtable = &g_000000014203A048;
    sub_0000000141234800(pThis->tMember);
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    return pThis;
}
