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

void sub_00000001410B1C80(void* pMember);   // 0x00000001410B1C80
void sub_00000001410B2360(void* pMember);   // 0x00000001410B2360
void sub_00000001410B18B0(void* pObject);   // 0x00000001410B18B0
struct Table_1410B2750
{
    void Destroy();   // 0x00000001410B2750
};

struct Object_14106FC20
{
    unsigned char pad00[0x20];
    unsigned char tMember[8];               // 0x20
};

// Destroys the owned object (its member at +0x20 first, then itself) and frees it through the default allocator.
// 0x000000014106FC20
void sub_000000014106FC20(Object_14106FC20** ppObject)
{
    Object_14106FC20* pObject = *ppObject;
    if (pObject)
    {
        sub_00000001410B1C80(pObject->tMember);
        sub_00000001410B2360(pObject->tMember);
        sub_00000001410B18B0(pObject);
        ((Table_1410B2750*)pObject)->Destroy();
        GetAllocator()->Free(pObject);
    }
}
