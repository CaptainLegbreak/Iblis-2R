struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis,int nId,void* pPayload);   // 0x0000000140A15F10

struct Owner_1409809B0
{
    char pad0000[0x1070];
    char tPool[8];                          // 0x1070
};

struct Handles_1409809B0
{
    void* pFirst;                           // 0x00, kind 0x11
    void* pSecond;                          // 0x08, kind 0x19
    void* pThird;                           // 0x10, kind 0x14
    void* p18;                              // 0x18
    int n20;                                // 0x20
};

// Returns the three handles to the owner's pool, then clears the record.
// 0x00000001409809B0
void sub_00000001409809B0(Handles_1409809B0* pThis, Owner_1409809B0* pOwner)
{
    void* pPool = pOwner->tPool;
    if (pThis->pFirst)
        sub_0000000140A15F10((Registry_140A15F10*)pPool, 0x11, pThis->pFirst);
    if (pThis->pSecond)
        sub_0000000140A15F10((Registry_140A15F10*)pPool, 0x19, pThis->pSecond);
    if (pThis->pThird)
        sub_0000000140A15F10((Registry_140A15F10*)pPool, 0x14, pThis->pThird);
    pThis->pFirst = 0;
    pThis->pSecond = 0;
    pThis->pThird = 0;
    pThis->p18 = 0;
    pThis->n20 = 0;
}
