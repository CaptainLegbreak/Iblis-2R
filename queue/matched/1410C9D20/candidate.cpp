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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001416D8E50[];   // 0x00000001416D8E50
void sub_00000001410CC170(void* pMember);   // 0x1410CC170
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x140077120

struct Object_1410C9D20
{
    const void* pVtbl;                      // 0x00
    char aPad08[0x28];                      // 0x08
    char aAt30[0x28];                       // 0x30
    char aAt58[0x28];                       // 0x58
    char aAt80[0x28];                       // 0x80
    char aAtA8[0x20];                       // 0xA8
};

// 0x00000001410C9D20
Object_1410C9D20* sub_00000001410C9D20(Object_1410C9D20* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416D8E50;
    sub_00000001410CC170(reinterpret_cast<char*>(pThis) + 0xA8);
    sub_00000001410CC170(reinterpret_cast<char*>(pThis) + 0x80);
    sub_00000001410CC170(reinterpret_cast<char*>(pThis) + 0x58);
    sub_00000001410CC170(reinterpret_cast<char*>(pThis) + 0x30);
    Member_14006EFD0(reinterpret_cast<D2BucketTable*>(reinterpret_cast<char*>(pThis) + 0x08));
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
