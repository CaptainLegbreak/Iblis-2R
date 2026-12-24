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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1401F4C80
{
    char unk0x00[0x30];
    void* pBuffer;                          // 0x30
};
struct Object;
void sub_00000001401F3490(Object* self);   // 0x00000001401F3490

// Frees the object's buffer, destroys it and frees the object itself.
// 0x00000001401F4C80
void sub_00000001401F4C80(void* pOwner, Object_1401F4C80* pObject)
{
    if (pObject)
    {
        sub_0000000140B3AC60()->Free(pObject->pBuffer);
        sub_00000001401F3490((Object*)pObject);
        GetAllocator()->Free(pObject);
    }
}
