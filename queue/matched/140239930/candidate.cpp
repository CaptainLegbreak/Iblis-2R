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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_140239930
{
    char unk0x00[0x30];
    void* pBuffer;                          // 0x30
};
struct Object;
void sub_0000000140238140(Object* self);   // 0x0000000140238140

// Frees the object's buffer, destroys it and frees the object itself.
// 0x0000000140239930
void sub_0000000140239930(void* pOwner, Object_140239930* pObject)
{
    if (pObject)
    {
        sub_0000000140BB4BD0()->Free(pObject->pBuffer);
        sub_0000000140238140((Object*)pObject);
        GetAllocator()->Free(pObject);
    }
}
