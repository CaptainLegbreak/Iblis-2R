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

void sub_00000001411362C0(void* pMember);   // 0x00000001411362C0
void sub_00000001411369A0(void* pMember);   // 0x00000001411369A0
void sub_0000000141135EF0(void* pObject);   // 0x0000000141135EF0
struct Table_141136D90
{
    void Destroy();   // 0x0000000141136D90
};

struct Object_1410F3F00
{
    unsigned char pad00[0x20];
    unsigned char tMember[8];               // 0x20
};

// Destroys the owned object (its member at +0x20 first, then itself) and frees it through the default allocator.
// 0x00000001410F3F00
void sub_00000001410F3F00(Object_1410F3F00** ppObject)
{
    Object_1410F3F00* pObject = *ppObject;
    if (pObject)
    {
        sub_00000001411362C0(pObject->tMember);
        sub_00000001411369A0(pObject->tMember);
        sub_0000000141135EF0(pObject);
        ((Table_141136D90*)pObject)->Destroy();
        GetAllocator()->Free(pObject);
    }
}
