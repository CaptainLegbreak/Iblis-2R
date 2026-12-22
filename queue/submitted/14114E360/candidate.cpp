struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417C6458[];   // 0x00000001417C6458
void sub_00000001411507B0(void* pMember);   // 0x1411507B0
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x140085E30

struct Object_14114E360
{
    const void* pVtbl;                      // 0x00
    char aPad08[0x28];                      // 0x08
    char aAt30[0x28];                       // 0x30
    char aAt58[0x28];                       // 0x58
    char aAt80[0x28];                       // 0x80
    char aAtA8[0x20];                       // 0xA8
};

// 0x000000014114E360
Object_14114E360* sub_000000014114E360(Object_14114E360* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417C6458;
    sub_00000001411507B0(reinterpret_cast<char*>(pThis) + 0xA8);
    sub_00000001411507B0(reinterpret_cast<char*>(pThis) + 0x80);
    sub_00000001411507B0(reinterpret_cast<char*>(pThis) + 0x58);
    sub_00000001411507B0(reinterpret_cast<char*>(pThis) + 0x30);
    Member_140079D20(reinterpret_cast<D2BucketTable*>(reinterpret_cast<char*>(pThis) + 0x08));
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
