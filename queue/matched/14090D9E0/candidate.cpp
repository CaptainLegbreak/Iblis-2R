// Shuts a target down: gives the views of its own record and of its two lists of records back to the owner's pool, leaves
// the owner's list and removes itself from the table of live targets.
struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300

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

    __forceinline void Release(Registry_1409A3300* pPool)
    {
        if (pFirst)
            sub_00000001409A3300(pPool, 0x11, pFirst);
        if (pSecond)
            sub_00000001409A3300(pPool, 0x19, pSecond);
        if (pThird)
            sub_00000001409A3300(pPool, 0x14, pThird);
        pFirst = 0;
        pSecond = 0;
        pThird = 0;
        p18 = 0;
        n20 = 0;
    }
};
void sub_000000014090DE10(Handles_14090DE10* pThis, Owner_14090DE10* pOwner);   // 0x000000014090DE10
struct Owner_14088FD90
{
    void Add(void* pItem);   // 0x000000014088FD90
};

struct List_14090D9E0
{
    Handles_14090DE10* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Target_14090D9E0
{
    void* pItem;                            // 0x00
    Handles_14090DE10 tOwn;                 // 0x08
    List_14090D9E0 aLists[2];               // 0x30

    void sub_000000014090D9E0(Owner_14090DE10* pOwner);
};

extern "C" int __isa_available;   // 0x000000014189C180

extern Target_14090D9E0* g_0000000141CFB0A0[256];   // 0x0000000141CFB0A0

inline void Forget(Target_14090D9E0* const& pTarget)
{
    for (Target_14090D9E0 **p = g_0000000141CFB0A0, **pEnd = p + 256; p != pEnd; ++p)
        *p = *p == pTarget ? nullptr : *p;
}

// 0x000000014090D9E0
void Target_14090D9E0::sub_000000014090D9E0(Owner_14090DE10* pOwner)
{
    sub_000000014090DE10(&tOwn, pOwner);
    Registry_1409A3300* pPool = reinterpret_cast<Registry_1409A3300*>(pOwner->tPool);
    for (Handles_14090DE10 *p = aLists[0].pData, *pEnd = p + aLists[0].nSize; p != pEnd; ++p)
        p->Release(pPool);
    for (Handles_14090DE10 *p = aLists[1].pData, *pEnd = p + aLists[1].nSize; p != pEnd; ++p)
        p->Release(pPool);
    reinterpret_cast<Owner_14088FD90*>(pOwner)->Add(pItem);
    aLists[0].nSize = 0;
    aLists[1].nSize = 0;
    if (pItem)
        Forget(this);
    pItem = nullptr;
}
