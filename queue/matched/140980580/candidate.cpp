// Shuts a target down: gives the views of its own record and of its two lists of records back to the owner's pool, leaves
// the owner's list and removes itself from the table of live targets.
struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10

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

    __forceinline void Release(Registry_140A15F10* pPool)
    {
        if (pFirst)
            sub_0000000140A15F10(pPool, 0x11, pFirst);
        if (pSecond)
            sub_0000000140A15F10(pPool, 0x19, pSecond);
        if (pThird)
            sub_0000000140A15F10(pPool, 0x14, pThird);
        pFirst = 0;
        pSecond = 0;
        pThird = 0;
        p18 = 0;
        n20 = 0;
    }
};
void sub_00000001409809B0(Handles_1409809B0* pThis, Owner_1409809B0* pOwner);   // 0x00000001409809B0
struct Owner_140901330
{
    void Add(void* pItem);   // 0x0000000140901330
};

struct List_140980580
{
    Handles_1409809B0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Target_140980580
{
    void* pItem;                            // 0x00
    Handles_1409809B0 tOwn;                 // 0x08
    List_140980580 aLists[2];               // 0x30

    void sub_0000000140980580(Owner_1409809B0* pOwner);
};

extern "C" int __isa_available;   // 0x000000014198B180

extern Target_140980580* g_0000000141DEA2A0[256];   // 0x0000000141DEA2A0

inline void Forget(Target_140980580* const& pTarget)
{
    for (Target_140980580 **p = g_0000000141DEA2A0, **pEnd = p + 256; p != pEnd; ++p)
        *p = *p == pTarget ? nullptr : *p;
}

// 0x0000000140980580
void Target_140980580::sub_0000000140980580(Owner_1409809B0* pOwner)
{
    sub_00000001409809B0(&tOwn, pOwner);
    Registry_140A15F10* pPool = reinterpret_cast<Registry_140A15F10*>(pOwner->tPool);
    for (Handles_1409809B0 *p = aLists[0].pData, *pEnd = p + aLists[0].nSize; p != pEnd; ++p)
        p->Release(pPool);
    for (Handles_1409809B0 *p = aLists[1].pData, *pEnd = p + aLists[1].nSize; p != pEnd; ++p)
        p->Release(pPool);
    reinterpret_cast<Owner_140901330*>(pOwner)->Add(pItem);
    aLists[0].nSize = 0;
    aLists[1].nSize = 0;
    if (pItem)
        Forget(this);
    pItem = nullptr;
}
