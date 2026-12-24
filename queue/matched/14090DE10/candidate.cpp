struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis,int nId,void* pPayload);   // 0x00000001409A3300

struct Owner_14090DE10
{
    char pad0000[0x1070];
    char tPool[8];                          // 0x1070
};

struct Handles_14090DE10
{
    void* pFirst;                           // 0x00, kind 0x11
    void* pSecond;                          // 0x08, kind 0x19
    void* pThird;                           // 0x10, kind 0x14
    void* p18;                              // 0x18
    int n20;                                // 0x20
};

// Returns the three handles to the owner's pool, then clears the record.
// 0x000000014090DE10
void sub_000000014090DE10(Handles_14090DE10* pThis, Owner_14090DE10* pOwner)
{
    void* pPool = pOwner->tPool;
    if (pThis->pFirst)
        sub_00000001409A3300((Registry_1409A3300*)pPool, 0x11, pThis->pFirst);
    if (pThis->pSecond)
        sub_00000001409A3300((Registry_1409A3300*)pPool, 0x19, pThis->pSecond);
    if (pThis->pThird)
        sub_00000001409A3300((Registry_1409A3300*)pPool, 0x14, pThis->pThird);
    pThis->pFirst = 0;
    pThis->pSecond = 0;
    pThis->pThird = 0;
    pThis->p18 = 0;
    pThis->n20 = 0;
}
